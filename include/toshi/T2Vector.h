#ifndef TOSHI_T2VECTOR_H
#define TOSHI_T2VECTOR_H

#include "toshi/Defines.h"
#include "toshi/TUtil.h"

// The fixed-capacity vector of OpenBarnyard (Toshi 2.0), with only the
// members this game's units use. T is stored inline, so the object is a
// count followed by MaxSize entries.
template <class T, TINT MaxSize>
class T2Vector {
public:
    class Iterator {
    public:
        Iterator() : m_iIndex(0), m_pVector(TNULL) {}
        Iterator(TINT a_iIndex, T2Vector *a_pVector)
            : m_iIndex(a_iIndex), m_pVector(a_pVector)
        {
        }
        // Out of line (T2SortedVector::FindInsertionPoint calls it).
        Iterator(T2Vector *a_pVector, TINT a_iIndex);
        Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}

        Iterator &operator=(const Iterator &a_rOther)
        {
            if (this != &a_rOther) {
                m_pVector = a_rOther.m_pVector;
                m_iIndex = a_rOther.m_iIndex;
            }
            return *this;
        }
        // Empty, but declared: a destroyed iterator leaves a zero in a register
        // behind it (AAINetwork::GetClosestNodes).
        ~Iterator() {}

        TBOOL operator!=(const Iterator &a_rOther) const
        {
            return m_iIndex != a_rOther.m_iIndex || m_pVector != a_rOther.m_pVector;
        }
        TBOOL operator==(const Iterator &a_rOther) const
        {
            return m_iIndex == a_rOther.m_iIndex && m_pVector == a_rOther.m_pVector;
        }
        Iterator &operator++()
        {
            m_iIndex++;
            return *this;
        }

        T &Value() { return m_pVector->m_aItems[m_iIndex]; }
        T *Get() { return &m_pVector->m_aItems[m_iIndex]; }
        TINT Index() const { return m_iIndex; }

        TINT m_iIndex;   // 0x0
        T2Vector *m_pVector; // 0x4
    };

    // The count is set before the items are built (ASoundManager's track
    // arrays).
    T2Vector() : m_iNumElements(0) {}

    TINT Size() const;
    TBOOL IsEmpty() const;
    // Clears every item, then the count (AParticleEmitterType's affectors).
    void Clear();
    T *PushBack();
    void PushBack(const T &a_rItem);
    T &Back();
    void PopBack();
    Iterator Begin();
    Iterator End();
    // Copies a_rOther's items; the items past them are reset to T().
    void Copy(const T2Vector &a_rOther);
    T2Vector &operator=(const T2Vector &a_rOther);
    // The items, as T2DynamicVector's Data().
    T *Data() { return m_aItems; }
    // Through a pointer to the items: GetClosestNodes' binary search keeps
    // that pointer in a register.
    T &At(TINT a_iIndex)
    {
        T *pItems = m_aItems;
        return pItems[a_iIndex];
    }
    Iterator GetIterator(TINT a_iIndex);
    Iterator Erase(const Iterator &a_rIterator);
    // Puts a_rItem at a_itInsertBefore, moving the items from there on up.
    Iterator InsertBefore(Iterator a_itInsertBefore, const T &a_rItem, TBOOL a_bUseMemMove = TFALSE);
    // Moves the items from a_iGapAt on up by a_iGapSize.
    void InsertGap(TINT a_iGapAt, TINT a_iGapSize, TBOOL a_bUseMemMove);

    TINT m_iNumElements; // 0x0
    T m_aItems[MaxSize]; // 0x4
};

// The members without a body are instantiated out of line in the
// unit that uses a given T2Vector (they have their own addresses there).
// These have a generic body (AParticleEmitterType's affectors); the other
// users write their copies as explicit specialisations.
template <class T, TINT MaxSize>
T2Vector<T, MaxSize>::Iterator::Iterator(T2Vector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

// Generic for the state controller's stack (game/AGameStateController.cpp); the
// other users write theirs as explicit specialisations.
template <class T, TINT MaxSize>
TINT T2Vector<T, MaxSize>::Size() const
{
    return m_iNumElements;
}

template <class T, TINT MaxSize>
TBOOL T2Vector<T, MaxSize>::IsEmpty() const
{
    return m_iNumElements == 0;
}

template <class T, TINT MaxSize>
void T2Vector<T, MaxSize>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        m_aItems[i] = T();

    m_iNumElements = 0;
}

template <class T, TINT MaxSize>
typename T2Vector<T, MaxSize>::Iterator T2Vector<T, MaxSize>::Begin()
{
    return Iterator(0, this);
}

template <class T, TINT MaxSize>
typename T2Vector<T, MaxSize>::Iterator T2Vector<T, MaxSize>::End()
{
    return Iterator(m_iNumElements, this);
}

template <class T, TINT MaxSize>
void T2Vector<T, MaxSize>::Copy(const T2Vector &a_rOther)
{
    TINT i;
    for (i = 0; i < a_rOther.m_iNumElements; i++)
        m_aItems[i] = a_rOther.m_aItems[i];

    for (; i < m_iNumElements; i++)
        m_aItems[i] = T();

    m_iNumElements = a_rOther.m_iNumElements;
}

template <class T, TINT MaxSize>
T2Vector<T, MaxSize> &T2Vector<T, MaxSize>::operator=(const T2Vector &a_rOther)
{
    Copy(a_rOther);
    return *this;
}

template <class T, TINT MaxSize>
T &T2Vector<T, MaxSize>::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <class T, TINT MaxSize>
void T2Vector<T, MaxSize>::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = T();
}

template <class T, TINT MaxSize>
void T2Vector<T, MaxSize>::PushBack(const T &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <class T, TINT MaxSize>
typename T2Vector<T, MaxSize>::Iterator T2Vector<T, MaxSize>::InsertBefore(Iterator a_itInsertBefore, const T &a_rItem,
                                                                            TBOOL a_bUseMemMove)
{
    InsertGap(a_itInsertBefore.Index(), 1, a_bUseMemMove);
    m_aItems[a_itInsertBefore.Index()] = a_rItem;
    return a_itInsertBefore;
}

template <class T, TINT MaxSize>
void T2Vector<T, MaxSize>::InsertGap(TINT a_iGapAt, TINT a_iGapSize, TBOOL a_bUseMemMove)
{
    if (a_iGapAt < m_iNumElements) {
        if (a_bUseMemMove) {
            TUtil::MemMove(&m_aItems[a_iGapAt + a_iGapSize], &m_aItems[a_iGapAt], (m_iNumElements - a_iGapAt) * sizeof(T));
        } else {
            for (TINT i = m_iNumElements - 1; i >= a_iGapAt; i--)
                m_aItems[i + a_iGapSize] = m_aItems[i];
        }
    }

    m_iNumElements += a_iGapSize;
}

#endif
