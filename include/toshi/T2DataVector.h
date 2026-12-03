#ifndef TOSHI_T2DATAVECTOR_H
#define TOSHI_T2DATAVECTOR_H

#include "toshi/T2DynamicVectorData.h"

// A growable array of T whose layout is T2DynamicVector's (allocator, grow
// size, count, capacity, elements: 0x14 bytes) without the virtual
// destructor, so no vtable pointer follows the data. The member functions
// are defined outside the class: GCC then makes them out-of-line template
// instances (the original's ANamedAnimation breakpoint list calls each of
// them, game/Unk7F022F6C.cpp).
template <class T>
class T2DataVector : public T2DynamicVectorData {
public:
    class Iterator {
    public:
        // Out of line, as T2DynamicVector's (T2SortedVector builds iterators).
        Iterator(T2DataVector *a_pVector, TINT a_iIndex);
        Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}

        TINT m_iIndex;           // 0x0
        T2DataVector *m_pVector; // 0x4
    };

    T2DataVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2DynamicVectorData(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(T))
    {
    }
    ~T2DataVector()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(T));
        else
            m_poElements = TNULL;
    }

    TINT Size() const;
    TINT Capacity() const;
    void Clear();
    // Makes room for a_iCount elements in all.
    void Reserve(TINT a_iCount);
    // Makes room for a_iCount more.
    void Grow(TINT a_iCount);
    // Inserts a_rItem before a_rIt (it is the T2SortedVector's insert).
    Iterator InsertBefore(const Iterator &a_rIt, const T &a_rItem);

    T &At(TINT a_iIndex) { return *(T *)(a_iIndex * sizeof(T) + (TUINT)m_poElements); }
};

template <class T>
T2DataVector<T>::Iterator::Iterator(T2DataVector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

template <class T>
TINT T2DataVector<T>::Size() const
{
    return m_iNumElements;
}

template <class T>
TINT T2DataVector<T>::Capacity() const
{
    return m_iAllocSize;
}

template <class T>
void T2DataVector<T>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((T *)m_poElements + i)->~T();
    m_iNumElements = 0;
}

template <class T>
void T2DataVector<T>::Reserve(TINT a_iCount)
{
    if (a_iCount > m_iAllocSize)
        Reallocate(a_iCount, sizeof(T));
}

template <class T>
void T2DataVector<T>::Grow(TINT a_iCount)
{
    T2GenericDynamicVector::Grow(a_iCount, sizeof(T));
}

template <class T>
typename T2DataVector<T>::Iterator T2DataVector<T>::InsertBefore(const Iterator &a_rIt, const T &a_rItem)
{
    InsertGap(a_rIt.m_iIndex, 1, sizeof(T));
    T *pElement = (T *)(a_rIt.m_iIndex * sizeof(T) + (TUINT)m_poElements);
    if (pElement != TNULL)
        *pElement = a_rItem;
    return a_rIt;
}

#endif
