#ifndef TOSHI_TMEMORY_H
#define TOSHI_TMEMORY_H

#include "toshi/Defines.h"
#include "toshi/TNodeList.h"
#include "toshi/TSingleton.h"

class TMutex;

// Toshi's memory manager (toshi/TMemory.cpp), as in OpenBarnyard's TMemory.cpp
// (the version without dlmalloc). Memory comes from memory blocks; each block
// keeps its free regions ("holes") in 9 lists by size. Each region starts with
// a MemNode. The one TMemory object is a TSingleton: its constructor stores it
// before the members are built, its destructor clears it after they are gone.
class TMemory : public TSingleton<TMemory> {
public:
    struct MemBlock;
    struct MemBlockSlot;

    // The header before each region. A hole is linked in its block's list;
    // a region in use ("process", bit 0 of uiSize) points at its block.
    struct MemNode {
        MemNode *pOwner; // 0x0: the region before this one
        TUINT uiSize;    // 0x4: size of the data, low 2 bits are flags
        union {
            MemNode *pNextHole; // 0x8
            MemBlock *pMemBlock;
        };
        MemNode *pPrevHole; // 0xC: the data of a region in use starts here

        void *GetDataRegionStart() const { return (void *)((TUINT)this + 0xC); }
        void *GetDataRegionEnd() const { return (void *)((TUINT)this + (uiSize & ~3) + 0xC); }
    };

    struct MemBlock {
        MemBlockSlot *m_pSlot;  // 0x00
        TUINT m_uiTotalSize1;   // 0x04
        MemBlock *m_pNextBlock; // 0x08
        TUINT m_uiTotalSize2;   // 0x0C
        MemNode *m_apHoles[9];  // 0x10
        MemNode *m_pFirstHole;  // 0x34
        TCHAR m_szSignature[8]; // 0x38: "#MB_uID"
        TCHAR m_szName[52];     // 0x40
        MemNode m_RootHole;     // 0x74
    }; // 0x84

    // The last 0x10 bytes of a block.
    struct MemBlockFooter {
        TUINT m_uiUnk1;          // 0x0
        TUINT m_uiSize;          // 0x4: a size of 0 in use, ends a walk over the regions
        MemBlock *m_pBlockOwner; // 0x8
        TUINT m_uiUnk4;          // 0xC
    };

    struct MemBlockSlot : public TNodeList<MemBlockSlot>::TNode {
        MemBlock *m_pPtr; // 0xC
    };

    // Memory statistics, as in OpenBarnyard (0x38 bytes).
    struct MemInfo {
        TUINT m_uiTotalSize;       // 0x00
        TUINT m_uiLogicTotalSize;  // 0x04
        TUINT m_uiTotalFree;       // 0x08
        TUINT m_uiLogicTotalFree;  // 0x0C
        TUINT m_uiTotalUsed;       // 0x10
        TUINT m_uiLogicTotalUsed;  // 0x14
        TINT m_iNumHoles;          // 0x18
        TINT m_iNumProcesses;      // 0x1C
        TUINT m_uiLargestHole;     // 0x20
        TUINT m_uiLargestProcess;  // 0x24
        TUINT m_uiSmallestHole;    // 0x28
        TUINT m_uiSmallestProcess; // 0x2C
        TUINT m_uiUnk3;            // 0x30
        TUINT m_uiUnk4;            // 0x34
    };

    TMemory();
    ~TMemory();

    static TBOOL IsProcess(MemNode *a_pNode) { return (a_pNode->uiSize & 1) ? TTRUE : TFALSE; }
    static TUINT GetNodeSize(MemNode *a_pNode) { return a_pNode->uiSize & ~3; }

    static TBOOL Initialise(TUINT a_uiHeapSize, TUINT a_uiReservedSize, TUINT a_uiUnused = 0);
    static void Deinitialise();
    static TUINT GetFreePhysicalMemory() __asm__("fn_7F29C750");
    static void SysFree(void *a_pMem) __asm__("fn_7F29C774");
    static void *SysAlloc(TUINT a_uiSize) __asm__("fn_7F29C7A4");
    static void *SysAllocClear(TUINT a_uiSize) __asm__("fn_7F29C7D8");
    static TUINT MapSizeToFreeList(TUINT a_uiSize);

    void *Alloc(TUINT a_uiSize, TUINT a_uiAlignment, MemBlock *a_pMemBlock, const TCHAR *a_szFileName, TINT a_iLineNum);
    TBOOL Free(const void *a_pMem);
    void *Realloc(void *a_pMem, TUINT a_uiSize, MemBlock *a_pMemBlock) __asm__("fn_7F29CD90");
    MemBlock *CreateMemBlockInPlace(void *a_pMem, TUINT a_uiSize, const TCHAR *a_szName);
    TBOOL FreeMemBlock(MemBlock *a_pMemBlock);
    MemBlock *CreateMemBlock(TUINT a_uiSize, const TCHAR *a_szName, MemBlock *a_pOwnerBlock, TINT a_iUnused = 0);
    MemBlock *CreateMemBlockInPlace2(void *a_pMem, TUINT a_uiSize, const TCHAR *a_szName) __asm__("fn_7F29D0DC");
    void DestroyMemBlock(MemBlock *a_pMemBlock);
    static void GetMemInfo(MemInfo &a_rMemInfo, MemBlock *a_pMemBlock);
    static void DumpMemInfo() __asm__("fn_7F29D2E4");
    static void DebugPrintHALMemInfo(const TCHAR *a_szText) __asm__("fn_7F29D2E8");
    static TBOOL TestMemIntegrity(MemBlock *a_pMemBlock) __asm__("fn_7F29D2EC");
    MemBlock *SetGlobalBlock(MemBlock *a_pMemBlock);
    MemBlock *GetGlobalBlock() const { return m_pGlobalBlock; }

    static TMutex *ms_pGlobalMutex;

    TUINT m_uiTotalAllocatedSize;           // 0x004 (TSingleton takes 0x000)
    TUINT m_uiReservedSize;                 // 0x008
    TUINT m_uiMainBlockSize;                // 0x00C
    TNodeList<MemBlockSlot> m_UsedBlocks;   // 0x010
    TNodeList<MemBlockSlot> m_FreeBlocks;   // 0x020
    MemBlockSlot m_aBlockSlots[32];         // 0x030
    void *m_pMemory;                        // 0x230
    MemBlock *m_pGlobalBlock;               // 0x234
    TUINT m_uiGlobalFlags;                  // 0x238
    TUINT m_uiUnk23C;                       // 0x23C
    TBOOL m_bFlag1;                         // 0x240
    TBOOL m_bFlag2;                         // 0x244
    TUINT m_auiUnk248[0x68 / 4];            // 0x248
}; // 0x2B0

// Toshi's allocation functions (OpenBarnyard's names). Every `new` and
// `delete` in the game inlines a call to TMalloc or TFree.
void *TMalloc(TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock = TNULL, const TCHAR *a_szFileName = TNULL,
              TINT a_iLineNum = -1);
void *TRealloc(void *a_pMem, TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock) __asm__("fn_7F29D604");
void *TMemalign(TUINT a_uiAlignment, TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock = TNULL);
void TFree(void *a_pMem);

// The game replaces the global operator new and delete.
inline void *operator new(TUINT a_uiSize)
{
    return TMalloc(a_uiSize, TNULL, TNULL, -1);
}

inline void operator delete(void *a_pMem)
{
    TFree(a_pMem);
}

// And the array forms (TModel::LoadTRB and ~TModel).
// The particle emitters allocate from one of the game's memory blocks.
inline void *operator new(TUINT a_uiSize, TMemory::MemBlock *a_pBlock)
{
    return TMalloc(a_uiSize, a_pBlock, TNULL, -1);
}

inline void *operator new[](TUINT a_uiSize)
{
    return TMalloc(a_uiSize, TNULL, TNULL, -1);
}

inline void *operator new[](TUINT a_uiSize, TMemory::MemBlock *a_pBlock)
{
    return TMalloc(a_uiSize, a_pBlock, TNULL, -1);
}

inline void operator delete[](void *a_pMem)
{
    TFree(a_pMem);
}

#endif
