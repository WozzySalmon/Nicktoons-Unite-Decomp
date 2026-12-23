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

    // As in OpenBarnyard: the arguments are taken by value, so they are
    // copied before Malloc is called. A unit that uses New includes <new>.
    template <class T>
    T *New() { return new (Malloc(sizeof(T))) T(); }
    template <class T, class A>
    T *New(A a_Arg) { return new (Malloc(sizeof(T))) T(a_Arg); }
    template <class T, class A1, class A2, class A3>
    T *New(A1 a_Arg1, A2 a_Arg2, A3 a_Arg3) { return new (Malloc(sizeof(T))) T(a_Arg1, a_Arg2, a_Arg3); }
    template <class T>
    void Delete(T *a_pObject) { a_pObject->~T(); Free(a_pObject); } // one line: see operator delete in TMemory.h
};

#endif
