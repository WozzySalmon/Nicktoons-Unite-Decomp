#ifndef TOSHI_TFREELIST_H
#define TOSHI_TFREELIST_H

#include "toshi/Defines.h"

// Toshi's free list (as in OpenJPOG): a pool of fixed-size items. 0x18 bytes.
// The code is in the unit at 0x7F28DF4C (not decompiled yet). The constructor
// links the list into a global chain (lbl_80196000) and doesn't keep the name.
class TFreeList {
public:
    TFreeList(TUINT a_uiItemSize, TINT a_iInitialSize, TINT a_iGrowSize, const TCHAR *a_szName) __asm__("fn_7F28E9A8");
    ~TFreeList(); // fn_7F28E9EC

    void *New(TUINT a_uiSize) __asm__("fn_7F28EA5C");
    void Delete(void *a_pData) __asm__("fn_7F28EAC8");
    // Grows the list to a_iCapacity items (as OpenJPOG's).
    void SetCapacity(TINT a_iCapacity) __asm__("fn_7F28EAEC");

    TFreeList *m_pPrevList; // 0x0
    TINT m_iCapacity;       // 0x4
    TUINT m_uiItemSize;     // 0x8
    void *m_pFreeHead;      // 0xC
    TINT m_iUnk10;          // 0x10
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
