// Unit 0x7F00668C-0x7F00694C: the game's three memory pools ("POOL_..."),
// their block allocators and the memory functions the game gives its TRB
// files. AApplication creates the pools at start-up.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TTRB.h"

// The virtual-memory area that main.dol maps (address and size).
extern void *g_pVirtualMemory __asm__("g_pVirtualMemory");
extern TUINT g_uiVirtualMemorySize __asm__("g_uiVirtualMemorySize");

// Returns 1 (toshi/TMemory.cpp); the pools start with it until created.
TMemory::MemBlock *Unk7F29C820() __asm__("fn_7F29C820");

struct APoolInfo {
    const TCHAR *m_szName;
    TINT m_iParent; // the pool it is made in (itself: Toshi's global block)
    TUINT m_uiSize;
};

static const APoolInfo s_aPools[3] = {
    { "POOL_FrequentAllocations", 0, 0xAF000 },
    { "POOL_Sound", 2, 0x40000 },
    { "POOL_VirtualMemory", 2, 0 },
};

// Not used by any code left in the game.
TINT g_iUnk8019562C __asm__("lbl_8019562C") = 1;

TMemory::MemBlock *g_apPoolBlocks[3] __asm__("g_apPoolBlocks") = { Unk7F29C820(), Unk7F29C820(), Unk7F29C820() };
AMemoryPoolAllocator g_aPoolAllocators[3] __asm__("g_aPoolAllocators");

void CreatePool(TINT a_iPool);
void DestroyPool(TINT a_iPool);

void CreatePool(TINT a_iPool)
{
    TMemory::MemBlock *pParent = TNULL;
    if (s_aPools[a_iPool].m_iParent != a_iPool)
        pParent = g_apPoolBlocks[s_aPools[a_iPool].m_iParent];

    if (a_iPool == 2) {
        g_apPoolBlocks[2] =
            TMemory::GetSingleton()->CreateMemBlockInPlace2(g_pVirtualMemory, g_uiVirtualMemorySize, s_aPools[2].m_szName);
    } else {
        TMemory::MemBlock *pBlock =
            TMemory::GetSingleton()->CreateMemBlock(s_aPools[a_iPool].m_uiSize, s_aPools[a_iPool].m_szName, pParent, 0);
        g_apPoolBlocks[a_iPool] = pBlock;
        AMemoryPoolAllocator *pAllocator = &g_aPoolAllocators[a_iPool];
        pAllocator->m_pMemBlock = pBlock;
    }
}

void DestroyPool(TINT a_iPool)
{
    TMemory::GetSingleton()->DestroyMemBlock(g_apPoolBlocks[a_iPool]);
    g_apPoolBlocks[a_iPool] = Unk7F29C820();
    AMemoryPoolAllocator *pAllocator = &g_aPoolAllocators[a_iPool];
    pAllocator->m_pMemBlock = TNULL;
}

// The TRB memory functions: Toshi's global block, then twice the virtual
// memory pool (32-byte aligned; the alignment argument isn't used).
void *MallocDefault(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData);
void FreeDefault(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData);
void *MallocPool2(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData);
void FreePool2(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData);
void *MallocPool2Too(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData);
void FreePool2Too(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData);

void *MallocDefault(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData)
{
    return TMemalign(32, a_uiSize, TNULL);
}

void FreeDefault(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData)
{
    TFree(a_pMem);
}

void *MallocPool2(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData)
{
    return TMemalign(32, a_uiSize, g_apPoolBlocks[2]);
}

void FreePool2(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData)
{
    TFree(a_pMem);
}

void *MallocPool2Too(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData)
{
    return TMemalign(32, a_uiSize, g_apPoolBlocks[2]);
}

void FreePool2Too(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData)
{
    TFree(a_pMem);
}
