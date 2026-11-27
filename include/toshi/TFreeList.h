#ifndef TOSHI_TFREELIST_H
#define TOSHI_TFREELIST_H

#include "toshi/Defines.h"

// Toshi's free list (as in OpenJPOG, without its counters): a pool of
// fixed-size items, 0x18 bytes. The code is in src/toshi/TFreeList.cpp. The
// constructor links the list into a global chain (ms_pLastList) and doesn't
// keep the name.
class TFreeList {
public:
    struct Node {
        Node *m_pNext;
    };

    TFreeList(TUINT a_uiItemSize, TINT a_iInitialSize, TINT a_iGrowSize, const TCHAR *a_szName);
    ~TFreeList();

    // Calls SetCapacity(m_iCapacity) on every free list. The name is unknown.
    static void Unk7F28E91C() __asm__("fn_7F28E91C");
    // Frees the blocks of every free list (as OpenBarnyard's).
    static void DeinitialiseAll();
    // Frees the list's blocks. The name is unknown.
    void Unk7F28EA14() __asm__("fn_7F28EA14");

    void *New(TUINT a_uiSize);
    void Delete(void *a_pData);
    // Grows the list to a_iCapacity items (as OpenJPOG's).
    void SetCapacity(TINT a_iCapacity);
    // Allocates a block of a_iNumber items; returns one, the others go into
    // the free list.
    Node *Allocate(TINT a_iNumber, TUINT a_uiSize);

    static TFreeList *ms_pLastList;

    TFreeList *m_pPrevList; // 0x0
    TINT m_iCapacity;       // 0x4
    TUINT m_uiItemSize;     // 0x8
    Node *m_pFreeHead;      // 0xC
    Node *m_pBlocks;        // 0x10
    TINT m_iGrowSize;       // 0x14
};

// The class's own operator new and delete use its free list. The placement
// new isn't declared throw(), so `new (p) T` doesn't test p for TNULL.
#define TDECLARE_FREELIST_ALLOCATOR(CLASS)                                          \
public:                                                                           \
    static void *operator new(unsigned int a_uiSize) { return ms_oFreeList.New(a_uiSize); } \
    static void *operator new(unsigned int, void *a_pPlace) { return a_pPlace; }  \
    static void operator delete(void *a_pData) { ms_oFreeList.Delete(a_pData); } \
    static TFreeList ms_oFreeList

#endif
