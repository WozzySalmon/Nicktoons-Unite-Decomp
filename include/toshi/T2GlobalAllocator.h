#ifndef TOSHI_T2GLOBALALLOCATOR_H
#define TOSHI_T2GLOBALALLOCATOR_H

// All functions of the two allocators below are inline, yet there is one copy
// of each, global, in toshi/TMemory.cpp, after its static initialiser, and
// their vtables are in that unit's .rodata. GCC's #pragma interface gives
// that: other units then only reference them, and the unit with
// `#pragma implementation "T2GlobalAllocator.h"` emits them. The base class
// is in toshi/T2Allocator.h, without the pragma: the original doesn't emit
// T2Allocator's own vtable in TMemory.cpp. The file name is ours.
#pragma interface

#include "toshi/T2Allocator.h"
#include "toshi/TMemory.h"

// Allocates from Toshi's global memory block (vtable _vt.17T2GlobalAllocator).
class T2GlobalAllocator : public T2Allocator {
public:
    virtual void *Malloc(TUINT a_uiSize) { return TMalloc(a_uiSize); }
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TMemalign(a_uiAlignment, a_uiSize); }
    virtual void Free(void *a_pMem) { TFree(a_pMem); }
    virtual TUINT GetUsedSize() const { return 0; }
    virtual TUINT GetCapacity() const { return 0; }
    virtual TBOOL CanAllocate(TUINT a_uiSize) const { return TTRUE; }
    virtual void *TryMalloc(TUINT a_uiSize) { return TMalloc(a_uiSize); }
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TMemalign(a_uiAlignment, a_uiSize); }
};

// Allocates from one memory block (vtable _vt.20AMemoryPoolAllocator), like OpenBarnyard's
// AMemoryPoolAllocator; the game keeps three at g_aPoolAllocators.
class AMemoryPoolAllocator : public T2Allocator {
public:
    // TSTRIPPED: toshi/TMemory.cpp writes every inline member of this header;
    // the original has no copy of the constructor.
    AMemoryPoolAllocator() TSTRIPPED;

    virtual void *Malloc(TUINT a_uiSize) { return TMalloc(a_uiSize, m_pMemBlock); }
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TMemalign(a_uiAlignment, a_uiSize, m_pMemBlock); }
    virtual void *Realloc(void *a_pMem, TUINT a_uiSize) { return TRealloc(a_pMem, a_uiSize, m_pMemBlock); }
    virtual void Free(void *a_pMem) { TFree(a_pMem); }
    virtual TUINT GetUsedSize() const { return 0; }
    virtual TUINT GetCapacity() const { return 0; }
    virtual TBOOL CanAllocate(TUINT a_uiSize) const { return TTRUE; }
    virtual void *TryMalloc(TUINT a_uiSize) { return TMalloc(a_uiSize, m_pMemBlock); }
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TMemalign(a_uiAlignment, a_uiSize, m_pMemBlock); }

    TMemory::MemBlock *m_pMemBlock; // 0x4
};

inline AMemoryPoolAllocator::AMemoryPoolAllocator() : m_pMemBlock(TNULL)
{
}

#endif
