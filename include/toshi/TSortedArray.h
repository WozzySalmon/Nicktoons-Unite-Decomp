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
    typedef typename TArray<T>::Iterator Iterator;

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

    // The first item equal to a_rcValue, or End().
    Iterator Find(const T &a_rcValue)
    {
        // The key is compared through its address, which the original keeps
        // in a register (`addi r4, r1, ...` then `lwz r10, 0(r4)`); using
        // a_rcValue directly lets the compiler fold the frame offset into
        // the load instead (TUnk80195D08::Unk7F1C5104/Unk7F1C5268 only differ
        // by this).
        const T *pValue = &a_rcValue;
        TINT iStart = 0;
        TINT iEnd = Size() - 1;
        while (iStart <= iEnd) {
            TINT iMiddle = (iStart + iEnd) / 2;
            TINT iResult = -SortResults()(m_pData[iMiddle], *pValue);
            if (iResult < 0) {
                iEnd = iMiddle - 1;
            } else if (iResult > 0) {
                iStart = iMiddle + 1;
            } else {
                for (iMiddle--; iMiddle >= iStart && SortResults()(m_pData[iMiddle], *pValue) == 0; iMiddle--)
                    ;
                Iterator oFound;
                oFound.m_poArray = this;
                oFound.m_iIndex = iMiddle + 1;
                return oFound;
            }
        }
        return End();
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

    void Insert(const Iterator &a_itInsertBefore, const T &a_rcItem)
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

// A key and its value (the names here are made up). The empty constructor and
// destructor are needed: the destructor gives new[] its count word and
// delete[] its (empty) loop over the items. With the copy constructor an item
// lives in one stack slot, not in registers, and the member-wise operator=
// copies it one member at a time.
template <class K, class V>
struct TKeyedItem {
    TKeyedItem() {}
    TKeyedItem(const K &a_Key) : m_Key(a_Key) {}
    TKeyedItem(const TKeyedItem &a_rOther) : m_Key(a_rOther.m_Key), m_Value(a_rOther.m_Value) {}
    TKeyedItem &operator=(const TKeyedItem &a_rOther)
    {
        m_Key = a_rOther.m_Key;
        m_Value = a_rOther.m_Value;
        return *this;
    }
    ~TKeyedItem() {}

    K m_Key;   // 0x0
    V m_Value; // 0x4
};

template <class K, class V>
struct TKeyedItemSort {
    TINT operator()(const TKeyedItem<K, V> &a_rcA, const TKeyedItem<K, V> &a_rcB) const
    {
        return a_rcA.m_Key - a_rcB.m_Key;
    }
};

// A TSortedArray of key/value items: the HUD's icon tables, the ability pod's
// hints, the power-up table and the upgrade groups (TUnk80195C40).
template <class K, class V>
class TKeyedArray : public TSortedArray<TKeyedItem<K, V>, TKeyedItemSort<K, V> > {
public:
    typedef TKeyedItem<K, V> Item;
    typedef typename TArray<Item>::Iterator Iterator;

    TKeyedArray(TINT a_iGrowSize, TINT a_iSize)
        : TSortedArray<Item, TKeyedItemSort<K, V> >(a_iGrowSize, a_iSize)
    {
    }

    // The first item with the key, or End().
    Iterator FindKey(K a_Key) { return this->Find(Item(a_Key)); }

    // TSortedArray::Insert with the position passed by value (OpenBarnyard's
    // T2Vector::InsertBefore): the index is then read from its stack slot,
    // not through a register holding the slot's address. The GUI property
    // sets need TSortedArray's own reference form.
    void InsertBefore(Iterator a_itInsertBefore, const Item &a_rcItem)
    {
        this->InsertGap(a_itInsertBefore.Index(), 1);
        (*this)[a_itInsertBefore.Index()] = a_rcItem;
    }

    // Adds an item after the ones with the same key. The item is a local of
    // this inline: the search and the insert then each form its address, as
    // in the original (a Push(item) would share one register).
    void Add(K a_Key, V a_Value)
    {
        TBOOL bNotUnique = TFALSE;
        Item oItem;
        oItem.m_Key = a_Key;
        oItem.m_Value = a_Value;
        InsertBefore(this->FindInsertionPoint(oItem, bNotUnique), oItem);
    }
};

#endif
