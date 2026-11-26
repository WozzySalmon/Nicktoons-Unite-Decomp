#ifndef TOSHI_TMEMORY_H
#define TOSHI_TMEMORY_H

#include "toshi/Defines.h"

// Toshi's allocator (fn_7F29D590): size, memory block (TNULL for the default
// block), source file and line (TNULL and -1 in the game's code).
extern "C" void *fn_7F29D590(TUINT a_uiSize, void *a_pMemBlock, const TCHAR *a_szFile, TINT a_iLine);

extern "C" void fn_7F29D568(void *a_pMem); // Toshi's free

// The game replaces the global operator new and delete; every `new` and
// `delete` inlines these calls.
inline void *operator new(TUINT a_uiSize)
{
    return fn_7F29D590(a_uiSize, TNULL, TNULL, -1);
}

inline void operator delete(void *a_pMem)
{
    fn_7F29D568(a_pMem);
}

class TMemoryHeap; // Toshi's memory block ("MemBlock" in OpenBarnyard)

class TMemory {
public:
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

    static void GetMemInfo(MemInfo &a_rMemInfo, TMemoryHeap *a_pMemBlock); // fn_7F29D138
    TMemoryHeap *GetGlobalBlock() { return m_pGlobalBlock; }

    TINT m_unk000[0x234 / 4];
    TMemoryHeap *m_pGlobalBlock; // 0x234
};

extern TMemory *lbl_80196080; // the TMemory instance

#endif
