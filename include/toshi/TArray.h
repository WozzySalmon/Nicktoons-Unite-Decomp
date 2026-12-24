#ifndef TOSHI_TARRAY_H
#define TOSHI_TARRAY_H

#include "toshi/TMemory.h"

// Toshi's growable array (0x10 bytes), as in OpenBarnyard's TGenericArray.
// Unlike OpenBarnyard's, the data comes from new[] (TMalloc, with a count in
// front for an element type with a destructor) and is copied one element
// at a time, and the iterator's ++ ends at index -1.
template <class T>
class TArray {
public:
    class Iterator {
    public:
        Iterator() : m_iIndex(0), m_poArray(TNULL) {}
        Iterator(TINT a_iIndex, TArray *a_poArray) : m_iIndex(a_iIndex), m_poArray(a_poArray) {}
        Iterator(TArray &a_rArray) : m_iIndex(0), m_poArray(&a_rArray) {}
        // Member by member. Declaring it keeps iterators in memory (stack
        // slots, not register pairs): PPropertyReader::LoadProperty only
        // matches with it.
        Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_poArray(a_rOther.m_poArray) {}

        TINT Index() const { return m_iIndex; }

        // Empty, but declared, as in the other containers: a destroyed iterator
        // leaves a zero in a register behind it (APictureHudElement::OnDetach).
        ~Iterator() {}

        // TNULL once the iteration has ended (index -1).
        T *operator->() const
        {
            if (m_iIndex < 0)
                return TNULL;
            return &m_poArray->m_pData[m_iIndex];
        }
        T &operator*() const { return m_poArray->m_pData[m_iIndex]; }

        // Written through ==, as OpenBarnyard has it: a loop on `it != end`
        // then keeps its test at the bottom without a materialised TBOOL
        // (PProperties::Sort, TGUIWindow::DeserialiseStateSlaves). Both
        // return a real bool: APictureHudElement::OnDetach materialises the
        // test with xori (the negation of a bool).
        bool operator!=(const Iterator &a_rIt) const { return !(*this == a_rIt); }
        bool operator==(const Iterator &a_rIt) const { return m_iIndex == a_rIt.m_iIndex; }

        Iterator &operator++()
        {
            m_iIndex++;
            if (m_iIndex >= m_poArray->m_iNumElements || m_iIndex == 0)
                m_iIndex = -1;
            return *this;
        }

        // Steps back; stops at -1 (before the first element).
        Iterator &operator--()
        {
            m_iIndex--;
            if (m_iIndex < -1)
                m_iIndex = -1;
            return *this;
        }

        TINT m_iIndex;      // 0x0
        TArray *m_poArray;  // 0x4
    };

    TArray() : m_iGrowSize(0), m_iNumElements(0), m_iNumAllocElements(0), m_pData(TNULL) {}

    TArray(TINT a_iGrowSize, TINT a_iSize)
    {
        m_iNumElements = 0;
        m_iGrowSize = a_iGrowSize;
        m_iNumAllocElements = a_iSize;
        if (m_iNumAllocElements > 0)
            m_pData = new T[m_iNumAllocElements];
        else
            m_pData = TNULL;
    }

    // Copying an array in this game allocates its whole data buffer at once
    // (TArray<TGUITextureAnimation::Frame>'s elements are then zeroed by
    // their constructor) instead of going through Resize.
    TArray(const TArray &a_rOther)
    {
        m_pData = TNULL;
        m_iNumElements = a_rOther.Size();
        m_iGrowSize = a_rOther.GetGrowSize();
        m_iNumAllocElements = a_rOther.Size();
        m_pData = new T[m_iNumAllocElements];
        for (TINT i = 0; i < m_iNumElements; i++)
            *(T *)(i * sizeof(T) + (TUINT)m_pData) = *(const T *)(i * sizeof(T) + (TUINT)a_rOther.m_pData);
    }

    // Frees the data and copies the other array as the copy constructor does
    // (TGUIManager::FindStyleReferences's TSumOfMinterms).
    TArray &operator=(const TArray &a_rOther)
    {
        if (m_pData)
            delete[] m_pData;
        m_iNumElements = a_rOther.Size();
        m_iGrowSize = a_rOther.GetGrowSize();
        m_iNumAllocElements = a_rOther.Size();
        m_pData = new T[m_iNumAllocElements];
        for (TINT i = 0; i < m_iNumElements; i++)
            *(T *)(i * sizeof(T) + (TUINT)m_pData) = *(const T *)(i * sizeof(T) + (TUINT)a_rOther.m_pData);
        return *this;
    }

    // delete[]: for an element type with a destructor GCC destroys the
    // elements and frees the block from its count in front
    // (ALoadTimeProfiler's TArray<TString8>); for the others it is TFree.
    ~TArray()
    {
        if (m_pData)
            delete[] m_pData;
    }

    // Empty: End(). Otherwise index 0 (StopRepeat builds the two
    // iterators in separate stack slots this way).
    Iterator Begin()
    {
        if (m_iNumElements == 0)
            return End();
        Iterator it;
        it.m_poArray = this;
        return it;
    }

    Iterator End()
    {
        Iterator it;
        it.m_poArray = this;
        it.m_iIndex = -1;
        return it;
    }

    Iterator Begin() const
    {
        if (m_iNumElements == 0)
            return End();
        Iterator it;
        it.m_poArray = const_cast<TArray *>(this);
        return it;
    }

    Iterator End() const
    {
        Iterator it;
        it.m_poArray = const_cast<TArray *>(this);
        it.m_iIndex = -1;
        return it;
    }

    // The iterator at an index, made the way Begin makes one and then
    // indexed (the name is made up).
    Iterator IteratorAt(TINT a_iIndex)
    {
        Iterator it;
        it.m_poArray = this;
        it.m_iIndex = a_iIndex;
        return it;
    }

    // The last element, read through an iterator whose index is set after
    // it is made (PPropertyReader::LoadProperty).
    T &Back()
    {
        Iterator it(*this);
        it.m_iIndex = m_iNumElements - 1;
        return *it;
    }

    TINT Size() const { return m_iNumElements; }

    void SetSize(TINT a_iSize) { m_iNumElements = a_iSize; }

    // Removes the element at a_rIterator, moving the later ones down
    // (TGUIWindow's focus map). The first test reads the iterator, not the
    // loop's counter: TGUIScreen's focus-grab loops copy the index into the
    // counter only after it.
    void Erase(const Iterator &a_rIterator)
    {
        if (a_rIterator.Index() < m_iNumElements - 1) {
            for (TINT i = a_rIterator.Index(); i < m_iNumElements - 1; i++)
                m_pData[i] = m_pData[i + 1];
        }
        m_iNumElements--;
    }

    TINT GetGrowSize() const { return m_iGrowSize; }

    T &operator[](TINT a_iIndex) { return m_pData[a_iIndex]; }

    const T &operator[](TINT a_iIndex) const { return m_pData[a_iIndex]; }

    T &Pop() { return m_pData[--m_iNumElements]; }

    // The element is stored through operator[] after the count has grown
    // (APictureHudElement::AddPicture).
    void Push(const T &a_rElement)
    {
        GrowBy(1);
        TINT iIndex = m_iNumElements;
        m_iNumElements++;
        (*this)[iIndex] = a_rElement;
    }

    // Grows the array by one element and returns it, as the property
    // reader's lists do (PPropertyReader::GetValue). The name is made up.
    T &PushBack()
    {
        GrowBy(1);
        return m_pData[m_iNumElements++];
    }

    void InsertBefore(Iterator a_itInsertBefore, const T &a_rElement)
    {
        TINT iIndex = a_itInsertBefore.m_iIndex;
        if (m_iNumAllocElements < m_iNumElements + 1) {
            TINT iNewSize = m_iNumAllocElements + TArrayMax(1, m_iGrowSize);
            T *pNewBuffer = new T[iNewSize];

            if (m_pData) {
                for (TINT i = iIndex; i > 0; i--)
                    pNewBuffer[i - 1] = m_pData[i - 1];

                for (TINT i = iIndex; i < m_iNumElements; i++)
                    pNewBuffer[i + 1] = m_pData[i];

                delete[] m_pData;
            }

            m_iNumAllocElements = iNewSize;
            m_pData = pNewBuffer;
        }
        else if (iIndex < m_iNumElements) {
            for (TINT i = m_iNumElements - 1; i >= iIndex; i--)
                m_pData[i + 1] = m_pData[i];
        }

        m_pData[iIndex] = a_rElement;
        m_iNumElements++;
    }

    void Clear()
    {
        TINT iZero = 0;
        if (iZero > m_iNumAllocElements) {
            Resize(iZero);
        }
        m_iNumElements = iZero;
    }

    // Makes the array a_iCount elements long, growing the buffer to exactly
    // that size when it is too small (AFloatHudElement::OnAttach). The name is
    // made up: the Toshi decomps have no such function.
    void SetNumElements(TINT a_iCount)
    {
        if (a_iCount > m_iNumAllocElements)
            Resize(a_iCount);
        m_iNumElements = a_iCount;
    }

    void GrowBy(TINT a_iGrowBy)
    {
        if (m_iNumElements + a_iGrowBy > m_iNumAllocElements) {
            Resize(TArrayMax(m_iNumAllocElements + m_iGrowSize, m_iNumElements + a_iGrowBy));
        }
    }

    void FreeData()
    {
        if (m_pData)
            delete[] m_pData;
        m_pData = TNULL;
        m_iNumAllocElements = 0;
        m_iNumElements = 0;
    }

    void Resize(TINT a_iNewSize)
    {
        if (a_iNewSize == 0) {
            FreeData();
        } else {
            T *pNewBuffer = new T[a_iNewSize];
            TINT iCopySize = TArrayMin(m_iNumElements, a_iNewSize);
            for (TINT i = 0; i < iCopySize; i++)
                pNewBuffer[i] = m_pData[i];
            m_iNumAllocElements = a_iNewSize;
            if (m_pData)
                delete[] m_pData;
            m_pData = pNewBuffer;
        }
    }

    // TMath::Min and Max: the code takes the values through references.
    static const TINT &TArrayMin(const TINT &a_rA, const TINT &a_rB)
    {
        const TINT *p = &a_rA;
        if (a_rA > a_rB)
            p = &a_rB;
        return *p;
    }

    static const TINT &TArrayMax(const TINT &a_rA, const TINT &a_rB)
    {
        const TINT *p = &a_rA;
        if (a_rA < a_rB)
            p = &a_rB;
        return *p;
    }

    TINT m_iGrowSize;         // 0x0
    TINT m_iNumElements;      // 0x4
    TINT m_iNumAllocElements; // 0x8
    T *m_pData;               // 0xC
};

#endif
