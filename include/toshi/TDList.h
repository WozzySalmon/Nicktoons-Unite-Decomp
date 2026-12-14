#ifndef TOSHI_TDLIST_H
#define TOSHI_TDLIST_H

#include "toshi/Defines.h"

// Toshi's intrusive doubly linked list and its priority-sorted form (names
// as in OpenJPOG and OpenBarnyard's TDList.h). The list holds a root node;
// an empty list's root points at itself. RemoveAll and TGenericPriList::Insert
// are out of line, in src/toshi/TDList.cpp.
class TGenericDList {
public:
    class TNode {
    public:
        TNode() : m_pNext(this), m_pPrev(this) {}

        TNode *Next() const { return m_pNext; }
        TNode *Prev() const { return m_pPrev; }

        void InsertAfter(TNode *a_pNode)
        {
            m_pPrev = a_pNode;
            m_pNext = a_pNode->m_pNext;
            a_pNode->m_pNext = this;
            m_pNext->m_pPrev = this;
        }
        void InsertBefore(TNode *a_pNode)
        {
            m_pNext = a_pNode;
            m_pPrev = a_pNode->m_pPrev;
            a_pNode->m_pPrev = this;
            m_pPrev->m_pNext = this;
        }
        void Remove()
        {
            m_pPrev->m_pNext = m_pNext;
            m_pNext->m_pPrev = m_pPrev;
            m_pNext = this;
            m_pPrev = this;
        }

        TNode *m_pNext; // 0x0
        TNode *m_pPrev; // 0x4
    };

    TGenericDList() {}
    ~TGenericDList() { RemoveAll(); }

    // Unlinks every node.
    void RemoveAll();

    TNode *Begin() const { return m_oRoot.m_pNext; }
    TNode *End() const { return const_cast<TNode *>(&m_oRoot); }
    TNode *Tail() const { return m_oRoot.m_pPrev; }
    TBOOL IsEmpty() const { return m_oRoot.m_pNext == &m_oRoot; }
    void InsertHead(TNode *a_pNode) { a_pNode->InsertAfter(&m_oRoot); }
    void InsertTail(TNode *a_pNode) { a_pNode->InsertBefore(&m_oRoot); }
    // Unlinks the first node and returns it, or TNULL when the list is
    // empty (PProperties::Sort; OpenJPOG's returns nothing).
    TNode *RemoveHead()
    {
        if (!IsEmpty()) {
            TNode *pNode = m_oRoot.m_pNext;
            pNode->Remove();
            return pNode;
        }
        return TNULL;
    }

    TNode m_oRoot; // 0x0
};

template <class T>
class TDList : public TGenericDList {
public:
    // A single pointer that walks to the list's root (OpenJPOG's TDList
    // Iterator). The null check on ++ comes from the game's code. As in
    // OpenJPOG, it has an empty destructor and compares through its
    // conversion to T*: the destructor keeps iterators in memory, and the
    // loops test the two pointers directly (ASSeqController::Unk7F23B224,
    // TUnk7F06A114::Unk7F06B158).
    class Iterator {
    public:
        Iterator() : m_pPtr(TNULL) {}
        Iterator(T *a_pPtr) : m_pPtr(a_pPtr) {}
        ~Iterator() {}

        operator T *() const { return m_pPtr; }
        T *operator->() const { return m_pPtr; }
        T &operator*() const { return *m_pPtr; }
        void operator++()
        {
            if (m_pPtr)
                m_pPtr = static_cast<T *>(m_pPtr->Next());
        }
        Iterator operator++(int)
        {
            Iterator itOld = *this;
            ++(*this);
            return itOld;
        }

        T *m_pPtr;
    };

    T *Begin() const { return static_cast<T *>(m_oRoot.m_pNext); }
    TNode *End() const { return const_cast<TNode *>(&m_oRoot); }
    T *Tail() const { return static_cast<T *>(m_oRoot.m_pPrev); }
    T *RemoveHead() { return static_cast<T *>(TGenericDList::RemoveHead()); }

    Iterator IteratorBegin() const { return Iterator(static_cast<T *>(m_oRoot.m_pNext)); }
    Iterator IteratorEnd() { return Iterator(static_cast<T *>(&m_oRoot)); }
};

// A list kept sorted by each node's priority (lowest first).
class TGenericPriList : public TGenericDList {
public:
    class TNode : public TGenericDList::TNode {
    public:
        TNode() { m_iPriority = 0; }

        TNode *Next() const { return static_cast<TNode *>(m_pNext); }
        TNode *Prev() const { return static_cast<TNode *>(m_pPrev); }
        void SetPriority(TINT a_iPriority) { m_iPriority = a_iPriority; }
        TINT GetPriority() const { return m_iPriority; }

        TINT m_iPriority; // 0x8
    };

    // Inserts the node after the nodes with the same or a lower priority.
    void Insert(TNode *a_pNode);
};

template <class T>
class TPriList : public TGenericPriList {
public:
    T *Begin() const { return static_cast<T *>(m_oRoot.m_pNext); }
    TGenericDList::TNode *End() const { return const_cast<TGenericDList::TNode *>(&m_oRoot); }
};

#endif
