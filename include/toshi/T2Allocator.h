#ifndef TOSHI_T2ALLOCATOR_H
#define TOSHI_T2ALLOCATOR_H

#include "toshi/Defines.h"

// Toshi's allocator interface (names as in OpenBarnyard). No data, so the vtable
// pointer is at 0. Only the first three virtual functions are known: TString8
// calls slot 1 (offset 0x8) to allocate and slot 3 (0x18) to free.
class T2Allocator {
public:
    virtual void *Malloc(TUINT a_uiSize);
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment);
    virtual void Free(void *a_pMem);
};

#endif
