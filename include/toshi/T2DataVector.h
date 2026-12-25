#ifndef TOSHI_T2DATAVECTOR_H
#define TOSHI_T2DATAVECTOR_H

#include "toshi/T2DynamicVectorData.h"

// A growable array of T whose layout is T2DynamicVector's (allocator, grow
// size, count, capacity, elements: 0x14 bytes) without the virtual
// destructor, so no vtable pointer follows the data. The member functions
// are defined outside the class: GCC then makes them out-of-line template
// instances (the original's ANamedAnimation breakpoint list calls each of
// them, game/ANamedAnimation.cpp).
template <class T>
class T2DataVector : public T2DynamicVectorData {
public:
    class Iterator {
    public:
        Iterator() {}
        // Out of line, as T2DynamicVector's (T2SortedVector builds iterators).
        Iterator(T2DataVector *a_pVector, TINT a_iIndex);
        // Inline (Begin, End and the sound manager's sample vector).
        Iterator(TINT a_iIndex, T2DataVector *a_pVector) : m_iIndex(a_iIndex), m_pVector(a_pVector) {}
        Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}

        T *operator->() { return &((T *)m_pVector->m_poElements)[m_iIndex]; }
        TBOOL operator!=(const Iterator &a_rOther) const
        {
            return m_iIndex != a_rOther.m_iIndex || m_pVector != a_rOther.m_pVector;
        }
        Iterator &operator++()
        {
            m_iIndex++;
            return *this;
        }

        TINT m_iIndex;           // 0x0
        T2DataVector *m_pVector; // 0x4
    };

    T2DataVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2DynamicVectorData(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(T))
    {
    }
    // An empty vector on the same allocator, then a copy of the elements.
    T2DataVector(const T2DataVector &a_rOther) : T2DynamicVectorData(a_rOther.m_pAllocator, 0, 0, 0)
    {
        *this = a_rOther;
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
    // Clear, then the generic Copy.
    void operator=(const T2DataVector &a_rOther);
    Iterator Begin();
    Iterator End();
    void PushBack(const T &a_rItem);
    // Destroys [a_rFrom, a_rTo) and moves the rest down.
    Iterator Erase(const Iterator &a_rFrom, const Iterator &a_rTo);
    // Drops the elements past a_iSize and reallocates to that capacity. The
    // name is unknown.
    void SetCapacity(TINT a_iSize);

    T &operator[](TINT a_iIndex) { return ((T *)m_poElements)[a_iIndex]; }

    T *Data() { return (T *)m_poElements; }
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

template <class T>
void T2DataVector<T>::operator=(const T2DataVector &a_rOther)
{
    Clear();
    Copy(a_rOther, sizeof(T));
}

template <class T>
typename T2DataVector<T>::Iterator T2DataVector<T>::Begin()
{
    return Iterator(0, this);
}

template <class T>
typename T2DataVector<T>::Iterator T2DataVector<T>::End()
{
    return Iterator(m_iNumElements, this);
}

template <class T>
void T2DataVector<T>::PushBack(const T &a_rItem)
{
    T2GenericDynamicVector::Grow(1, sizeof(T));
    T *pElement = (T *)(m_iNumElements * sizeof(T) + (TUINT)m_poElements);
    if (pElement != TNULL)
        *pElement = a_rItem;
    m_iNumElements++;
}

template <class T>
typename T2DataVector<T>::Iterator T2DataVector<T>::Erase(const Iterator &a_rFrom, const Iterator &a_rTo)
{
    TINT iFrom = a_rFrom.m_iIndex;
    TINT iTo = a_rTo.m_iIndex;
    for (TINT i = iFrom; i < iTo; i++)
        ((T *)m_poElements + i)->~T();
    TUtil::MemMove(&(*this)[iFrom], &(*this)[iTo], (m_iNumElements - iTo) * sizeof(T));
    m_iNumElements -= a_rTo.m_iIndex - a_rFrom.m_iIndex;
    return Iterator(a_rFrom.m_iIndex, this);
}

template <class T>
void T2DataVector<T>::SetCapacity(TINT a_iSize)
{
    if (a_iSize < m_iNumElements)
        Erase(Iterator(a_iSize, this), Iterator(m_iNumElements, this));
    Reallocate(a_iSize, sizeof(T));
}

#endif
