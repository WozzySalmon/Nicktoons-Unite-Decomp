// Unit 0x7F299EC0-0x7F29A0DC: a stack of fixed-size items that takes its
// memory in blocks, then its copies of the vector template's functions. Not
// in the other Toshi games: the names are unknown.

#include <new>
#include "game/T2GenericDynamicStack.h"

// The global allocator object, in toshi/TMemory.cpp.
extern T2GlobalAllocator g_oGlobalAllocator;

T2GenericDynamicStack::T2GenericDynamicStack(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize)
    : m_pAllocator(a_pAllocator), m_iItemSize(0), m_iBlockItems(0), m_iCount(0),
      m_vBlocks(&g_oGlobalAllocator, 0x40, 0x40)
{
    Init(a_pAllocator, a_iBlockItems, a_iItemSize);
}

void T2GenericDynamicStack::Push()
{
    if (m_iCount == (m_iCount / m_iBlockItems) * m_iBlockItems) {
        void *pBlock = m_pAllocator->Malloc(m_iBlockItems * m_iItemSize);
        m_vBlocks.PushBack(pBlock);
    }
    m_iCount++;
}

void T2GenericDynamicStack::Pop()
{
    m_iCount--;
    if (m_iCount == (m_iCount / m_iBlockItems) * m_iBlockItems) {
        void *pBlock = m_vBlocks.Back();
        m_vBlocks.PopBack();
        m_pAllocator->Free(pBlock);
    }
}

void T2GenericDynamicStack::Init(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize)
{
    m_pAllocator = a_pAllocator;
    m_iItemSize = a_iItemSize;
    m_iBlockItems = a_iBlockItems;
    m_iCount = 0;
}

void T2BlockPointerVector::PushBack(void *const &a_rValue)
{
    Grow(1, sizeof(void *));
    new (&((void **)m_poElements)[m_iNumElements]) (void *)(a_rValue);
    m_iNumElements++;
}

void *&T2BlockPointerVector::Back()
{
    return ((void **)m_poElements)[m_iNumElements - 1];
}

void T2BlockPointerVector::PopBack()
{
    m_iNumElements--;
}
