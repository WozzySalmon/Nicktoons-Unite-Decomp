#ifndef TOSHI_T2VECTOR_H
#define TOSHI_T2VECTOR_H

#include "toshi/Defines.h"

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
        Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}

        Iterator &operator=(const Iterator &a_rOther)
        {
            if (this != &a_rOther) {
                m_pVector = a_rOther.m_pVector;
                m_iIndex = a_rOther.m_iIndex;
            }
            return *this;
        }
        TBOOL operator!=(const Iterator &a_rOther) const
        {
            return m_iIndex != a_rOther.m_iIndex || m_pVector != a_rOther.m_pVector;
        }
        Iterator &operator++()
        {
            m_iIndex++;
            return *this;
        }

        T &Value() { return m_pVector->At(m_iIndex); }
        T *Get() { return &m_pVector->At(m_iIndex); }
        TINT Index() const { return m_iIndex; }

        TINT m_iIndex;   // 0x0
        T2Vector *m_pVector; // 0x4
    };

    T2Vector() { m_iNumElements = 0; }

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
    T &At(TINT a_iIndex) { return m_aItems[a_iIndex]; }
    Iterator GetIterator(TINT a_iIndex);
    Iterator Erase(const Iterator &a_rIterator);

    TINT m_iNumElements; // 0x0
    T m_aItems[MaxSize]; // 0x4
};

// The members without a body are instantiated out of line in the
// unit that uses a given T2Vector (they have their own addresses there).
// These have a generic body (AParticleEmitterType's affectors); the other
// users write their copies as explicit specialisations.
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

#endif
