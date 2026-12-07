#ifndef TOSHI_TSORTEDARRAY_H
#define TOSHI_TSORTEDARRAY_H

#include "toshi/TArray.h"

// A TArray kept sorted by SortResults (the name is made up; PPropertyReader's
// definition blocks and AFloatHudElement's shown numbers use it). The search
// is T2SortedVector::FindInsertionPoint, but it compares the stored item with
// the new one and negates the result; an insert into a full buffer copies
// the items around the gap into the new buffer.
template <class T, class SortResults>
class TSortedArray : public TArray<T> {
public:
    // Like TArray's iterator, but copied member by member: the search's
    // result goes straight into the by-value argument of Insert. (TArray's
    // own iterator copies as a block; its users differ with this one.)
    class Iterator {
    public:
        Iterator() : m_iIndex(0), m_poArray(TNULL) {}
        Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_poArray(a_rOther.m_poArray) {}

        TINT Index() const { return m_iIndex; }

        TINT m_iIndex;            // 0x0
        TSortedArray *m_poArray;  // 0x4
    };

    TSortedArray(TINT a_iGrowSize, TINT a_iSize) : TArray<T>(a_iGrowSize, a_iSize) {}

    // The place a_rcValue goes, after any equal items.
    Iterator FindInsertionPoint(const T &a_rcValue, TBOOL &a_rbNotUnique)
    {
        TINT iSearchStart = 0;
        TINT iSearchEnd = Size() - 1;
        a_rbNotUnique = TFALSE;

        while (iSearchStart <= iSearchEnd) {
            TINT iMiddle = (iSearchStart + iSearchEnd) / 2;
            TINT iSortResult = -SortResults()(m_pData[iMiddle], a_rcValue);

            if (iSortResult < 0) {
                iSearchEnd = iMiddle - 1;
            } else if (iSortResult > 0) {
                iSearchStart = iMiddle + 1;
            } else {
                for (iMiddle++; iMiddle <= iSearchEnd && SortResults()(m_pData[iMiddle], a_rcValue) == 0; iMiddle++)
                    ;

                a_rbNotUnique = TTRUE;
                Iterator it;
                it.m_poArray = this;
                it.m_iIndex = iMiddle;
                return it;
            }
        }

        Iterator it;
        it.m_poArray = this;
        it.m_iIndex = iSearchStart;
        return it;
    }

    // Opens a gap of a_iCount elements at a_iIndex. A full buffer is
    // replaced by a larger one with the elements copied around the gap.
    void InsertGap(TINT a_iIndex, TINT a_iCount)
    {
        TINT i;
        if (m_iNumElements + a_iCount > m_iNumAllocElements) {
            TINT iNewSize = m_iNumAllocElements + TArrayMax(a_iCount, m_iGrowSize);
            T *pNewBuffer = new T[iNewSize];
            TINT iNumElements = m_iNumElements;
            if (m_pData) {
                if (a_iIndex > 0) {
                    for (i = 0; i < a_iIndex; i++)
                        pNewBuffer[i] = m_pData[i];
                }
                if (iNumElements - a_iIndex > 0) {
                    for (i = a_iIndex; i < iNumElements; i++)
                        pNewBuffer[i + a_iCount] = m_pData[i];
                }
                if (m_pData)
                    delete[] m_pData;
            }
            m_iNumAllocElements = iNewSize;
            m_pData = pNewBuffer;
            m_iNumElements += a_iCount;
        } else {
            if (a_iIndex < m_iNumElements) {
                for (i = m_iNumElements - 1; i >= a_iIndex; i--)
                    m_pData[i + a_iCount] = m_pData[i];
            }
            m_iNumElements += a_iCount;
        }
    }

    void Insert(Iterator a_itInsertBefore, const T &a_rcItem)
    {
        InsertGap(a_itInsertBefore.Index(), 1);
        (*this)[a_itInsertBefore.Index()] = a_rcItem;
    }

    void Push(const T &a_rcValue)
    {
        TBOOL bNotUnique = TFALSE;
        Insert(FindInsertionPoint(a_rcValue, bNotUnique), a_rcValue);
    }

    // Drops the last element, if there is one.
    void PopBack()
    {
        if (m_iNumElements > 0)
            m_iNumElements--;
    }
};

#endif
