#ifndef GAME_T2GENERICDYNAMICSTACK_H
#define GAME_T2GENERICDYNAMICSTACK_H

#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"

// The vector of block pointers inside a block stack (0x14 bytes). Its
// destructor is not virtual and is inline in every function that destroys a
// stack. PushBack, Back and PopBack are the template's (T2DynamicVector<T>, T
// a pointer type), emitted in game/T2GenericDynamicStack.cpp; Clear's copy is
// in game/AApplication.cpp.
class T2BlockPointerVector : public T2GenericDynamicVector {
public:
    T2BlockPointerVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2GenericDynamicVector(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(void *))
    {
    }
    ~T2BlockPointerVector()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(void *));
        else
            m_poElements = TNULL;
    }

    void PushBack(void *const &a_rValue);
    void *&Back();
    void PopBack();
    void Clear();
};

// A stack of fixed-size items that takes its memory in blocks: Push takes a
// new block of a_iBlockItems items of a_iItemSize bytes from the allocator
// every a_iBlockItems pushes, Pop frees it again. The blocks are kept in a
// vector of pointers. The code is in src/game/T2GenericDynamicStack.cpp; the
// derived classes add the typed functions.
class T2GenericDynamicStack {
public:
    T2GenericDynamicStack(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize);

    void Push();
    void Pop();
    void Init(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize);

    void **Blocks() { return (void **)m_vBlocks.m_poElements; }

    T2Allocator *m_pAllocator;      // 0x0
    TINT m_iItemSize;               // 0x4
    TINT m_iBlockItems;             // 0x8
    TINT m_iCount;                  // 0xC
    T2BlockPointerVector m_vBlocks; // 0x10: the elements pointer is at 0x20
};

#endif
