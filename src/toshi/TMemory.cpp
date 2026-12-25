// Toshi's memory manager (0x7F29C358-0x7F29D968), as in OpenBarnyard's
// TMemory.cpp without dlmalloc. The file also emits the two allocators of
// toshi/T2GlobalAllocator.h (#pragma implementation) and the global allocator object.
#pragma implementation "T2GlobalAllocator.h"

#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TDebug.h"
#include "toshi/TMemory.h"
#include "toshi/TMutex.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

// The OS heap functions (Nintendo SDK): OSAllocFromHeap, OSFreeToHeap, OSCheckHeap.
extern "C" void *fn_80014E30(TINT a_iHeap, TUINT a_uiSize);
extern "C" void fn_80014F2C(TINT a_iHeap, void *a_pMem);
extern "C" TINT fn_80015094(TINT a_iHeap);
// Debug printf (in another unit).

static inline void *TAlignPointerUp(void *a_pPtr, TUINT a_uiAlignment)
{
    return (void *)(((TUINT)a_pPtr + a_uiAlignment - 1) & ~(a_uiAlignment - 1));
}

const TCHAR *g_szUnusedBlockName = "_unused";
const TCHAR *g_szFreedSignature = "xxxxxxx";
const TCHAR *g_szBlockSignature = "#MB_uID";

template <> TMemory *TSingleton<TMemory>::ms_pSingleton = TNULL;
TMutex *TMemory::ms_pGlobalMutex = TNULL;

T2GlobalAllocator g_oGlobalAllocator;

TMemory::TMemory()
{
    m_uiTotalAllocatedSize = 0;
    for (TINT i = 0; i < 32; i++) {
        m_aBlockSlots[i].m_pPtr = TNULL;
        m_FreeBlocks.InsertTail(&m_aBlockSlots[i]);
    }
    TUtil::MemSet(m_auiUnk248, 0, sizeof(m_auiUnk248));
    m_bFlag1 = TFALSE;
    m_bFlag2 = TTRUE;
}

TMemory::~TMemory()
{
    m_UsedBlocks.RemoveAll();
    m_FreeBlocks.RemoveAll();
}

TBOOL TMemory::Initialise(TUINT a_uiHeapSize, TUINT a_uiReservedSize, TUINT a_uiUnused)
{
    TMemory *pMemory = (TMemory *)SysAllocClear(sizeof(TMemory));
    new (pMemory) TMemory();
    pMemory->m_pMemory = TNULL;
    pMemory->m_pGlobalBlock = TNULL;
    pMemory->m_uiGlobalFlags = 0;
    pMemory->m_uiUnk23C = 0;
    ms_pGlobalMutex = (TMutex *)SysAlloc(sizeof(TMutex));
    ms_pGlobalMutex->Create();
    pMemory->m_uiReservedSize = a_uiReservedSize;
    pMemory->m_uiTotalAllocatedSize = (a_uiHeapSize == 0) ? GetFreePhysicalMemory() : a_uiHeapSize;
    pMemory->m_uiMainBlockSize = pMemory->m_uiTotalAllocatedSize - a_uiReservedSize;
    pMemory->m_pMemory = SysAlloc(pMemory->m_uiTotalAllocatedSize);
    pMemory->SetGlobalBlock(
        pMemory->CreateMemBlockInPlace(pMemory->m_pMemory, pMemory->m_uiTotalAllocatedSize, "Toshi"));
    DebugPrintHALMemInfo("TOSHI Memory info directly after initialisation of Toshi memory system.");
    return TTRUE;
}

void TMemory::Deinitialise()
{
    TMemory *pMemory = GetSingleton();
    void *pMem = pMemory->m_pMemory;
    pMemory->~TMemory();
    ms_pGlobalMutex->Destroy();
    SysFree(ms_pGlobalMutex);
    ms_pGlobalMutex = TNULL;
    SysFree(pMem);
    SysFree(pMemory);
}

TUINT TMemory::GetFreePhysicalMemory()
{
    return fn_80015094(0);
}

void TMemory::SysFree(void *a_pMem)
{
    if (a_pMem)
        fn_80014F2C(0, a_pMem);
}

void *TMemory::SysAlloc(TUINT a_uiSize)
{
    if (a_uiSize == 0)
        a_uiSize = 1;
    return fn_80014E30(0, a_uiSize);
}

void *TMemory::SysAllocClear(TUINT a_uiSize)
{
    void *pMem = SysAlloc(a_uiSize);
    if (pMem)
        TUtil::MemSet(pMem, 0, a_uiSize);
    return pMem;
}

TBOOL fn_7F29C820() __asm__("fn_7F29C820");
TBOOL fn_7F29C820()
{
    return TTRUE;
}

TUINT TMemory::MapSizeToFreeList(TUINT a_uiSize)
{
    TFLOAT fSize = (TFLOAT)(TINT)(((a_uiSize + 3) & ~3) - 1);
    TUINT uiExponentSign = (*(TINT *)&fSize) >> 23;
    TUINT uiResult = uiExponentSign - 127;
    if (uiResult & 1)
        uiResult = uiExponentSign - 126;
    uiResult = uiResult >> 1;
    if (uiResult != 0)
        uiResult = uiResult - 1;
    if (uiResult > 8)
        uiResult = 8;
    return uiResult;
}

void *TMemory::Alloc(TUINT a_uiSize, TUINT a_uiAlignment, MemBlock *a_pMemBlock, const TCHAR *a_szFileName,
                     TINT a_iLineNum)
{
    TMutexLock oLock(ms_pGlobalMutex);
    TUINT uiRequestedSize = a_uiSize;
    void *pAllocatedAddress = TNULL;
    MemNode *pMemNode = TNULL;

    if (uiRequestedSize < 4)
        a_uiSize = 4;
    if (a_uiAlignment < 8)
        a_uiAlignment = 8;

    if (a_uiAlignment < 4) {
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s], trying to alloc [%d]\n", a_pMemBlock->m_szName,
                           uiRequestedSize);
        return TNULL;
    }
    if (a_pMemBlock == TNULL)
        a_pMemBlock = m_pGlobalBlock;
    if (a_uiSize == 0) {
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s], trying to alloc [%d]\n", a_pMemBlock->m_szName,
                           uiRequestedSize);
        return TNULL;
    }

    TUINT uiAlignedSize = (a_uiSize + 3) & ~3;
    TUINT uiRequiredSize = uiAlignedSize + sizeof(MemNode);

    for (TUINT uiNodeId = MapSizeToFreeList(uiAlignedSize); uiNodeId <= 8; uiNodeId++) {
        for (pMemNode = a_pMemBlock->m_apHoles[uiNodeId]; pMemNode != TNULL; pMemNode = pMemNode->pNextHole) {
            pAllocatedAddress = TAlignPointerUp(pMemNode->GetDataRegionStart(), a_uiAlignment);
            TUINT uiDataRegionStart = (TUINT)pAllocatedAddress;
            TUINT uiDataRegionEnd = (TUINT)pMemNode->GetDataRegionEnd();
            TUINT uiDataRegionSize = uiDataRegionEnd - uiDataRegionStart;

            if (uiDataRegionEnd <= uiDataRegionStart || uiDataRegionSize < uiAlignedSize)
                continue;

            // The node address is computed in the else branch and again
            // after the if (GCSE then adds it to the owner branch as well).
            MemNode *pOwner = pMemNode->pOwner;
            if (pOwner)
                pOwner->uiSize = (pOwner->uiSize & 3) | ((TUINT)pAllocatedAddress - 0xC - (TUINT)pOwner->GetDataRegionStart());
            else if ((MemNode *)((TUINT)pAllocatedAddress - 0xC) != pMemNode)
                a_pMemBlock->m_pFirstHole = (MemNode *)((TUINT)pAllocatedAddress - 0xC);

            MemNode *pAllocNode = (MemNode *)((TUINT)pAllocatedAddress - 0xC);

            if (uiDataRegionSize <= uiRequiredSize) {
                MemNode *pPrev = pMemNode->pPrevHole;
                if (pPrev)
                    pPrev->pNextHole = pMemNode->pNextHole;
                else
                    a_pMemBlock->m_apHoles[uiNodeId] = pMemNode->pNextHole;

                MemNode *pNext = pMemNode->pNextHole;
                if (pNext)
                    pNext->pPrevHole = pMemNode->pPrevHole;

                // From here on pMemNode is the allocated node.
                MemNode *pHole = pMemNode;
                pMemNode = pAllocNode;
                if (pHole != pMemNode) {
                    // The node after the hole now belongs to the allocated one.
                    TUINT uiNextOffset = GetNodeSize(pHole) + 0xC;
                    ((MemNode *)(uiDataRegionStart - 0xC))->pOwner = pHole->pOwner;
                    ((MemNode *)((TUINT)pHole + uiNextOffset))->pOwner = pMemNode;
                }

                pAllocNode->uiSize = uiDataRegionSize | 1 | GetSingleton()->m_uiGlobalFlags;
                pAllocNode->pMemBlock = a_pMemBlock;
                return (void *)uiDataRegionStart;
            }
            else {
                MemNode *pPrev = pMemNode->pPrevHole;
                if (pPrev)
                    pPrev->pNextHole = pMemNode->pNextHole;
                else
                    a_pMemBlock->m_apHoles[uiNodeId] = pMemNode->pNextHole;

                MemNode *pNext = pMemNode->pNextHole;
                if (pNext)
                    pNext->pPrevHole = pMemNode->pPrevHole;

                MemNode *pHole = pMemNode;
                pMemNode = pAllocNode;
                if (pHole != pMemNode) {
                    // The node after the hole now belongs to the allocated one.
                    TUINT uiNextOffset = GetNodeSize(pHole) + 0xC;
                    ((MemNode *)(uiDataRegionStart - 0xC))->pOwner = pHole->pOwner;
                    ((MemNode *)((TUINT)pHole + uiNextOffset))->pOwner = pMemNode;
                }

                MemNode *pNewNode = (MemNode *)(uiDataRegionStart + uiAlignedSize);

                pAllocNode->uiSize = uiDataRegionSize | 1 | GetSingleton()->m_uiGlobalFlags;
                pAllocNode->pMemBlock = a_pMemBlock;
                pNewNode->uiSize = (TUINT)pAllocNode + GetNodeSize(pAllocNode) - uiDataRegionStart - uiAlignedSize;
                pAllocNode->uiSize = (uiAlignedSize + uiDataRegionStart - (TUINT)pAllocNode - 0xC) | 1 |
                                     GetSingleton()->m_uiGlobalFlags;
                pAllocNode->pMemBlock = a_pMemBlock;
                pNewNode->pOwner = pAllocNode;

                // The list index reuses the loop counter (the original
                // does not strength-reduce the m_apHoles index in the loop).
                uiNodeId = MapSizeToFreeList(GetNodeSize(pNewNode));
                MemNode *pOldNode = a_pMemBlock->m_apHoles[uiNodeId];
                pNewNode->pNextHole = pOldNode;
                if (pOldNode)
                    pOldNode->pPrevHole = pNewNode;
                pNewNode->pPrevHole = TNULL;
                a_pMemBlock->m_apHoles[uiNodeId] = pNewNode;
                *(MemNode **)pNewNode->GetDataRegionEnd() = pNewNode;
                return (void *)uiDataRegionStart;
            }
        }
    }

    if (pMemNode == TNULL) {
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s]\n", a_pMemBlock->m_szName, uiRequestedSize);
        pAllocatedAddress = TNULL;
    }
    return pAllocatedAddress;
}

TBOOL TMemory::Free(const void *a_pMem)
{
    TMutexLock oLock(ms_pGlobalMutex);

    if (((TUINT)a_pMem & 3) != 0 || a_pMem == TNULL)
        return TFALSE;

    MemNode *pAllocationNode = (MemNode *)((TUINT)a_pMem - 0xC);
    TBOOL bUnk = TFALSE;
    TUINT uiAllocationSize = pAllocationNode->uiSize & ~3;
    MemBlock *pMemBlock = pAllocationNode->pMemBlock;
    pAllocationNode->uiSize = uiAllocationSize;
    MemNode *pNextLyingNode = (MemNode *)((TUINT)pAllocationNode + uiAllocationSize + 0xC);
    MemNode *pOwner = pAllocationNode->pOwner;

    if (pOwner && !IsProcess(pOwner)) {
        TUINT uiOwnerSize = pOwner->uiSize & ~3;
        pOwner->uiSize = (pOwner->uiSize & 3) | (uiOwnerSize + uiAllocationSize + 0xC);
        pNextLyingNode->pOwner = pOwner;
        pAllocationNode = pOwner;

        if (MemNode *pPrev = pOwner->pPrevHole)
            pPrev->pNextHole = pOwner->pNextHole;
        else
            pMemBlock->m_apHoles[MapSizeToFreeList(uiOwnerSize)] = pOwner->pNextHole;

        if (MemNode *pNext = pOwner->pNextHole)
            pNext->pPrevHole = pOwner->pPrevHole;
    }

    if (!IsProcess(pNextLyingNode)) {
        if (MemNode *pPrev = pNextLyingNode->pPrevHole)
            pPrev->pNextHole = pNextLyingNode->pNextHole;
        else
            pMemBlock->m_apHoles[MapSizeToFreeList(pNextLyingNode->uiSize & ~3)] = pNextLyingNode->pNextHole;

        if (MemNode *pNext = pNextLyingNode->pNextHole)
            pNext->pPrevHole = pNextLyingNode->pPrevHole;

        pAllocationNode->uiSize = (pAllocationNode->uiSize & 3) |
                                  ((pAllocationNode->uiSize & ~3) + (pNextLyingNode->uiSize & ~3) + 0xC);
        *(MemNode **)((TUINT)pNextLyingNode + (pNextLyingNode->uiSize & ~3) + 0xC) = pAllocationNode;
    }

    if (!bUnk) {
        TUINT uiId = MapSizeToFreeList(pAllocationNode->uiSize & ~3);
        pAllocationNode->pPrevHole = TNULL;
        MemNode *pOld = pMemBlock->m_apHoles[uiId];
        pAllocationNode->pNextHole = pOld;
        if (pOld)
            pOld->pPrevHole = pAllocationNode;
        pMemBlock->m_apHoles[uiId] = pAllocationNode;
    }

    return TTRUE;
}

void *TMemory::Realloc(void *a_pMem, TUINT a_uiSize, MemBlock *a_pMemBlock)
{
    return TNULL;
}

// pHole is set before the free lists are cleared and is reused for the block's
// last node (the footer: a node in use, owned by the block, that ends a walk
// over the regions), as the original's registers show.
TMemory::MemBlock *TMemory::CreateMemBlockInPlace(void *a_pMem, TUINT a_uiSize, const TCHAR *a_szName)
{
    TMutexLock oLock(ms_pGlobalMutex);

    if (!a_pMem || a_uiSize == 0 || m_FreeBlocks.IsEmpty())
        return TNULL;

    MemBlock *pBlock = (MemBlock *)((TUINT)a_pMem & ~3);
    a_uiSize = ((TUINT)a_pMem + a_uiSize) & ~3;
    a_uiSize -= (TUINT)pBlock;
    MemBlock *pMemBlock = pBlock;

    if (pMemBlock) {
        pMemBlock->m_pSlot = m_FreeBlocks.RemoveHead();
        m_UsedBlocks.InsertHead(pMemBlock->m_pSlot);
        pMemBlock->m_pSlot->m_pPtr = pMemBlock;
    }

    if (a_uiSize != 0) {
        MemNode *pHole = &pMemBlock->m_RootHole;
        pMemBlock->m_uiTotalSize1 = a_uiSize;
        for (TUINT i = 0; i < 9; i++)
            pMemBlock->m_apHoles[i] = TNULL;
        pBlock->m_pFirstHole = pHole;

        TUINT uiHoleSize = a_uiSize - (sizeof(MemBlock) + sizeof(MemNode) - 4);
        pHole->pNextHole = TNULL;
        pHole->pPrevHole = TNULL;
        pHole->pOwner = TNULL;
        pHole->uiSize = uiHoleSize;
        pMemBlock->m_apHoles[MapSizeToFreeList(uiHoleSize & ~3)] = pHole;

        pHole = (MemNode *)((TUINT)pMemBlock + a_uiSize) - 1;
        pHole->pMemBlock = TNULL;
        pHole->pPrevHole = TNULL;
        pHole->pOwner = TNULL;
        pHole->uiSize = GetSingleton()->m_uiGlobalFlags | 1;
        pHole->pMemBlock = pBlock;

        pBlock->m_pNextBlock = pBlock;
        pBlock->m_uiTotalSize2 = a_uiSize;
        TStringManager::String8Copy(pMemBlock->m_szSignature, g_szBlockSignature, -1);
        TStringManager::String8Copy(pMemBlock->m_szName, a_szName, -1);
    }
    else
        pMemBlock = TNULL;

    return pMemBlock;
}

TBOOL TMemory::FreeMemBlock(MemBlock *a_pMemBlock)
{
    TMutexLock oLock(ms_pGlobalMutex);

    a_pMemBlock->m_pSlot->Remove();
    m_FreeBlocks.InsertHead(a_pMemBlock->m_pSlot);
    CreateMemBlockInPlace(a_pMemBlock, a_pMemBlock->m_uiTotalSize1, g_szUnusedBlockName);
    TStringManager::String8Copy(a_pMemBlock->m_szSignature, g_szFreedSignature, -1);

    a_pMemBlock->m_pSlot->Remove();
    m_FreeBlocks.InsertHead(a_pMemBlock->m_pSlot);
    return TTRUE;
}

TMemory::MemBlock *TMemory::CreateMemBlock(TUINT a_uiSize, const TCHAR *a_szName, MemBlock *a_pOwnerBlock, TINT a_iUnused)
{
    void *pMem = Alloc(a_uiSize, 8, a_pOwnerBlock, TNULL, -1);
    return CreateMemBlockInPlace(pMem, a_uiSize, a_szName);
}

TMemory::MemBlock *TMemory::CreateMemBlockInPlace2(void *a_pMem, TUINT a_uiSize, const TCHAR *a_szName)
{
    return CreateMemBlockInPlace(a_pMem, a_uiSize, a_szName);
}

void TMemory::DestroyMemBlock(MemBlock *a_pMemBlock)
{
    FreeMemBlock(a_pMemBlock);
    Free(a_pMemBlock);
}

void TMemory::GetMemInfo(MemInfo &a_rMemInfo, MemBlock *a_pMemBlock)
{
    TMutexLock oLock(ms_pGlobalMutex);

    if (!a_pMemBlock)
        a_pMemBlock = GetSingleton()->m_pGlobalBlock;

    a_rMemInfo.m_uiUnk3 = 28;
    a_rMemInfo.m_uiUnk4 = 28;
    a_rMemInfo.m_uiTotalSize = 0;
    a_rMemInfo.m_uiLogicTotalSize = 0;
    a_rMemInfo.m_uiLargestHole = 0;
    a_rMemInfo.m_uiLargestProcess = 0;
    a_rMemInfo.m_uiSmallestHole = 0;
    a_rMemInfo.m_uiSmallestProcess = 0;
    a_rMemInfo.m_uiTotalFree = 0;
    a_rMemInfo.m_uiLogicTotalFree = 0;
    a_rMemInfo.m_uiTotalUsed = 0;
    a_rMemInfo.m_uiLogicTotalUsed = 0;
    a_rMemInfo.m_iNumHoles = 0;
    a_rMemInfo.m_iNumProcesses = 0;
    MemNode *pHole = a_pMemBlock->m_pFirstHole;
    TUINT uiTotalSize = a_pMemBlock->m_uiTotalSize1;
    TUINT uiUnk = (TUINT)pHole - (TUINT)a_pMemBlock - 88;
    a_rMemInfo.m_uiUnk3 = uiUnk;
    a_rMemInfo.m_uiTotalSize = uiTotalSize;
    a_rMemInfo.m_uiLogicTotalSize = uiTotalSize;
    a_rMemInfo.m_uiSmallestProcess = (TUINT)-1;
    a_rMemInfo.m_uiSmallestHole = (TUINT)-1;
    a_rMemInfo.m_uiUnk4 = uiUnk;
    a_rMemInfo.m_uiLargestProcess = 0;
    a_rMemInfo.m_uiLargestHole = 0;

    TUINT uiNodeSize = pHole->uiSize;

    while ((uiNodeSize & ~3) != 0) {
        a_rMemInfo.m_uiUnk3 += sizeof(MemNode) - 4;
        TUINT uiHoleSize = pHole->uiSize & ~3;

        if (IsProcess(pHole)) {
            a_rMemInfo.m_iNumProcesses++;
            a_rMemInfo.m_uiTotalUsed += uiHoleSize;
            if (uiHoleSize > a_rMemInfo.m_uiLargestProcess)
                a_rMemInfo.m_uiLargestProcess = uiHoleSize;
            if (uiHoleSize < a_rMemInfo.m_uiSmallestProcess)
                a_rMemInfo.m_uiSmallestProcess = uiHoleSize;
        }
        else {
            a_rMemInfo.m_iNumHoles++;
            a_rMemInfo.m_uiTotalFree += uiHoleSize;
            if (uiHoleSize > a_rMemInfo.m_uiLargestHole)
                a_rMemInfo.m_uiLargestHole = uiHoleSize;
            if (uiHoleSize < a_rMemInfo.m_uiSmallestHole)
                a_rMemInfo.m_uiSmallestHole = uiHoleSize;
        }

        pHole = (MemNode *)pHole->GetDataRegionStart();
        pHole = (MemNode *)((TUINT)pHole + uiHoleSize);
        uiNodeSize = pHole->uiSize;
    }

    a_rMemInfo.m_uiLogicTotalUsed += a_rMemInfo.m_uiTotalUsed + a_rMemInfo.m_uiUnk4;
    a_rMemInfo.m_uiLogicTotalFree = a_rMemInfo.m_uiTotalFree;

    if (a_rMemInfo.m_uiSmallestHole == (TUINT)-1)
        a_rMemInfo.m_uiSmallestHole = 0;
}

// The original's .rodata has these strings after Alloc's, but no function
// uses them: an inline function that the compiler never emitted wrote them.
// This stand-in prints a MemInfo with them; the real one is unknown.
static inline void DebugPrintMemInfo(const TMemory::MemInfo &a_rInfo, TINT a_iId)
{
    TDebug_FinalPrintf("TMemoryManager: Memory Info Dump [%d]:\n{\n", a_iId);
    TDebug_FinalPrintf("Total Size=%d\n", a_rInfo.m_uiTotalSize);
    TDebug_FinalPrintf("Total Size=%d - Logic\n", a_rInfo.m_uiLogicTotalSize);
    TDebug_FinalPrintf("Total Free=%d\n", a_rInfo.m_uiTotalFree);
    TDebug_FinalPrintf("Logic Total Free=%d\n", a_rInfo.m_uiLogicTotalFree);
    TDebug_FinalPrintf("Total Used=%d\n", a_rInfo.m_uiTotalUsed);
    TDebug_FinalPrintf("Logic Total Used=%d\n", a_rInfo.m_uiLogicTotalUsed);
    TDebug_FinalPrintf("Total Holes=%d\n", a_rInfo.m_iNumHoles);
    TDebug_FinalPrintf("Total Processes=%d\n", a_rInfo.m_iNumProcesses);
    TDebug_FinalPrintf("Largest Hole=%d\n", a_rInfo.m_uiLargestHole);
    TDebug_FinalPrintf("Largest Process=%d\n", a_rInfo.m_uiLargestProcess);
    TDebug_FinalPrintf("Smallest Hole=%d\n", a_rInfo.m_uiSmallestHole);
    TDebug_FinalPrintf("Smallest Process=%d\n", a_rInfo.m_uiSmallestProcess);
    TDebug_FinalPrintf("}\n");
}

void TMemory::DumpMemInfo()
{
}

void TMemory::DebugPrintHALMemInfo(const TCHAR *a_szText)
{
}

// Walks every node of the block, then every free list, and checks the links.
// One exit: each failure clears bResult and jumps to the lock's release (the
// copies of that are merged after register allocation). The node counter is
// checked at the end of both branches, pNode walks the free lists too, and an
// empty list sets bResult again, as in the original.
TBOOL TMemory::TestMemIntegrity(MemBlock *a_pMemBlock)
{
    TMutexLock oLock(ms_pGlobalMutex);

    if (!a_pMemBlock)
        a_pMemBlock = GetSingleton()->m_pGlobalBlock;

    MemNode *pNode = a_pMemBlock->m_pFirstHole;
    MemInfo oInfo;
    TUINT uiTotalSize = a_pMemBlock->m_uiTotalSize1;
    oInfo.m_uiTotalSize = uiTotalSize;
    oInfo.m_uiLogicTotalSize = uiTotalSize;
    TUINT uiUnk = (TUINT)pNode - (TUINT)a_pMemBlock - 88;
    TUINT uiMaxNodes = a_pMemBlock->m_uiTotalSize1 / 12;
    oInfo.m_uiTotalSize = 0;
    oInfo.m_uiTotalFree = 0;
    oInfo.m_uiLogicTotalFree = 0;
    oInfo.m_uiTotalUsed = 0;
    oInfo.m_iNumHoles = 0;
    oInfo.m_iNumProcesses = 0;
    oInfo.m_uiSmallestProcess = (TUINT)-1;
    oInfo.m_uiSmallestHole = (TUINT)-1;
    oInfo.m_uiLargestProcess = 0;
    oInfo.m_uiLargestHole = 0;
    oInfo.m_uiUnk3 = uiUnk;
    oInfo.m_uiUnk4 = uiUnk;
    oInfo.m_uiLogicTotalUsed = uiUnk;
    TBOOL bFoundProcess = TFALSE;
    TBOOL bResult = TTRUE;

    while (GetNodeSize(pNode) != 0) {
        TUINT uiSize = GetNodeSize(pNode);
        oInfo.m_uiLogicTotalUsed += sizeof(MemBlock) - sizeof(MemNode);

        if (IsProcess(pNode)) {
            if (!bFoundProcess)
                bFoundProcess = TTRUE;
            if (pNode->pMemBlock != a_pMemBlock) {
                bResult = TFALSE;
                goto end;
            }
            oInfo.m_iNumProcesses++;
            oInfo.m_uiTotalUsed += uiSize;
            oInfo.m_uiLogicTotalUsed += uiSize;
            if (uiSize > oInfo.m_uiLargestProcess)
                oInfo.m_uiLargestProcess = uiSize;
            if (uiSize < oInfo.m_uiSmallestProcess)
                oInfo.m_uiSmallestProcess = uiSize;
            if (--uiMaxNodes == 0) {
                bResult = TFALSE;
                goto end;
            }
        }
        else {
            oInfo.m_iNumHoles++;
            oInfo.m_uiTotalFree += uiSize;
            if (uiSize > oInfo.m_uiLargestHole)
                oInfo.m_uiLargestHole = uiSize;
            if (uiSize < oInfo.m_uiSmallestHole)
                oInfo.m_uiSmallestHole = uiSize;
            if (--uiMaxNodes == 0) {
                bResult = TFALSE;
                goto end;
            }
        }

        MemNode *pPrev = pNode;
        pNode = (MemNode *)pNode->GetDataRegionStart();
        pNode = (MemNode *)((TUINT)pNode + uiSize);
        if (pNode->pOwner != pPrev && GetNodeSize(pNode) != 0) {
            bResult = TFALSE;
            goto end;
        }
    }

    {
        TINT iNumListedHoles = 0;
        uiMaxNodes = a_pMemBlock->m_uiTotalSize1 / 12;

        for (TUINT i = 0; i < 9; i++) {
            TINT iIndex = 0;
            pNode = a_pMemBlock->m_apHoles[i];
            if (pNode == TNULL) {
                bResult = TTRUE;
                continue;
            }
            for (; pNode != TNULL; pNode = pNode->pNextHole) {
                if (IsProcess(pNode)) {
                    bResult = TFALSE;
                    goto end;
                }
                if (iIndex != 0) {
                    if (pNode->pPrevHole->pNextHole != pNode) {
                        bResult = TFALSE;
                        goto end;
                    }
                }
                else if (pNode->pPrevHole != TNULL) {
                    bResult = TFALSE;
                    goto end;
                }
                iNumListedHoles++;
                iIndex++;
                if (--uiMaxNodes == 0) {
                    bResult = TFALSE;
                    goto end;
                }
            }
        }

        if (iNumListedHoles != oInfo.m_iNumHoles)
            bResult = TFALSE;
    }

end:
    return bResult;
}

void TFree(void *a_pMem)
{
    TMemory::GetSingleton()->Free(a_pMem);
}

void *TMalloc(TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock, const TCHAR *a_szFileName, TINT a_iLineNum)
{
    TMemory *pMemory = TMemory::GetSingleton();
    if (!a_pMemBlock)
        a_pMemBlock = pMemory->GetGlobalBlock();
    void *pMem = pMemory->Alloc(a_uiSize, 8, a_pMemBlock, a_szFileName, a_iLineNum);
    if (!pMem)
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s]\n", a_pMemBlock->m_szName, a_uiSize);
    return pMem;
}

void *TRealloc(void *a_pMem, TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock)
{
    if (!a_pMemBlock)
        a_pMemBlock = TMemory::GetSingleton()->GetGlobalBlock();
    void *pMem = TMemory::GetSingleton()->Realloc(a_pMem, a_uiSize, a_pMemBlock);
    if (!pMem)
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s]\n", a_pMemBlock->m_szName, a_uiSize);
    return pMem;
}

void *TMemalign(TUINT a_uiAlignment, TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock)
{
    if (!a_pMemBlock)
        a_pMemBlock = TMemory::GetSingleton()->GetGlobalBlock();
    void *pMem = TMemory::GetSingleton()->Alloc(a_uiSize, a_uiAlignment, a_pMemBlock, TNULL, -1);
    if (!pMem)
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s]\n", a_pMemBlock->m_szName, a_uiSize);
    return pMem;
}

TMemory::MemBlock *TMemory::SetGlobalBlock(MemBlock *a_pMemBlock)
{
    MemBlock *pOldMemBlock = m_pGlobalBlock;
    m_pGlobalBlock = a_pMemBlock;
    return pOldMemBlock;
}

typedef char TMemorySizeCheck[sizeof(TMemory) == 0x2B0 ? 1 : -1];
