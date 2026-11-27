// Unit 0x7F299EC0-0x7F29A0DC: a stack of fixed-size items that takes its
// memory in blocks, then its copies of the vector template's functions. Not
// in the other Toshi games: the names are unknown.

#include <new>
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"

// The global allocator object, in toshi/TMemory.cpp.
extern T2GlobalAllocator lbl_80197624;

// The block stack: Push takes a new block of a_iBlockItems items of
// a_iItemSize bytes from the allocator every a_iBlockItems pushes, Pop frees
// it again. The blocks are kept in a vector of pointers.

class TUnkPointerVector : public T2GenericDynamicVector {
public:
    TUnkPointerVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2GenericDynamicVector(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(void *))
    {
    }

    // The template's functions (T2DynamicVector<T>, T a pointer type).
    void PushBack(void *const &a_rValue) __asm__("fn_7F29A050");
    void *&Back() __asm__("fn_7F29A0B4");
    void PopBack() __asm__("fn_7F29A0CC");
};

class TUnk7F299EC0 {
public:
    TUnk7F299EC0(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize) __asm__("fn_7F299EC0");

    void Push() __asm__("fn_7F299F38");
    void Pop() __asm__("fn_7F299FB8");
    void Init(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize) __asm__("fn_7F29A038");

    T2Allocator *m_pAllocator;  // 0x0
    TINT m_iItemSize;           // 0x4
    TINT m_iBlockItems;         // 0x8
    TINT m_iCount;              // 0xC
    TUnkPointerVector m_vBlocks; // 0x10
};

TUnk7F299EC0::TUnk7F299EC0(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize)
    : m_pAllocator(a_pAllocator), m_iItemSize(0), m_iBlockItems(0), m_iCount(0),
      m_vBlocks(&lbl_80197624, 0x40, 0x40)
{
    Init(a_pAllocator, a_iBlockItems, a_iItemSize);
}

void TUnk7F299EC0::Push()
{
    if (m_iCount == (m_iCount / m_iBlockItems) * m_iBlockItems) {
        void *pBlock = m_pAllocator->Malloc(m_iBlockItems * m_iItemSize);
        m_vBlocks.PushBack(pBlock);
    }
    m_iCount++;
}

void TUnk7F299EC0::Pop()
{
    m_iCount--;
    if (m_iCount == (m_iCount / m_iBlockItems) * m_iBlockItems) {
        void *pBlock = m_vBlocks.Back();
        m_vBlocks.PopBack();
        m_pAllocator->Free(pBlock);
    }
}

void TUnk7F299EC0::Init(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize)
{
    m_pAllocator = a_pAllocator;
    m_iItemSize = a_iItemSize;
    m_iBlockItems = a_iBlockItems;
    m_iCount = 0;
}

void TUnkPointerVector::PushBack(void *const &a_rValue)
{
    Grow(1, sizeof(void *));
    new (&((void **)m_poElements)[m_iNumElements]) (void *)(a_rValue);
    m_iNumElements++;
}

void *&TUnkPointerVector::Back()
{
    return ((void **)m_poElements)[m_iNumElements - 1];
}

void TUnkPointerVector::PopBack()
{
    m_iNumElements--;
}

