#ifndef TOSHI_T2ALLOCATOR_H
#define TOSHI_T2ALLOCATOR_H

#include "toshi/Defines.h"

// Toshi's allocator interface (names and order as in OpenBarnyard). No data,
// so the vtable pointer is at 0. TString8's calls confirm slot 1 (offset 0x8,
// allocate) and slot 3 (0x18, free).
class T2Allocator {
public:
    virtual void *Malloc(TUINT a_uiSize) = 0;
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment) = 0;
    virtual void Free(void *a_pMem) = 0;
    virtual TBOOL CanAllocate(TUINT a_uiSize) const = 0;
    virtual void *TryMalloc(TUINT a_uiSize) = 0;
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment) = 0;
    virtual TUINT GetUsedSize() const = 0;
    virtual TUINT GetCapacity() const = 0;
};

#endif
