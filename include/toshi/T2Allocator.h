#ifndef TOSHI_T2ALLOCATOR_H
#define TOSHI_T2ALLOCATOR_H

#include "toshi/Defines.h"

// Toshi's allocator interface. No data, so the vtable pointer is at 0. The global
// allocator's vtable (lbl_800AEA88) has these 8 slots after the empty slot 0. The
// names and order are OpenBarnyard's; TString8's calls confirm slot 1 (offset 0x8,
// allocate) and slot 3 (0x18, free).
class T2Allocator {
public:
    virtual void *Malloc(TUINT a_uiSize);
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment);
    virtual void Free(void *a_pMem);
    virtual TBOOL CanAllocate(TUINT a_uiSize) const;
    virtual void *TryMalloc(TUINT a_uiSize);
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment);
    virtual TUINT GetUsedSize() const;
    virtual TUINT GetCapacity() const;
};

#endif
