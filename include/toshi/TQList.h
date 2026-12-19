#ifndef TOSHI_TQLIST_H
#define TOSHI_TQLIST_H

#include "toshi/Defines.h"

// Toshi's small intrusive doubly linked list (OpenBarnyard's TQList): T
// derives from TQList<T>::TNode, and the root is a node that points at itself
// when the list is empty. Unlike TNodeList, a node doesn't know its list.
template <class T>
class TQList {
public:
    class TNode {
    public:
        TNode()
        {
            m_pNext = static_cast<T *>(this);
            m_pPrev = static_cast<T *>(this);
        }
        // The local matched (TGlobalEmitter's static initialiser): written
        // twice, GCC reuses the register that holds the root's address.
        ~TNode()
        {
            m_pPrev->m_pNext = m_pNext;
            m_pNext->m_pPrev = m_pPrev;
            T *pThis = static_cast<T *>(this);
            m_pNext = pThis;
            m_pPrev = pThis;
        }

        TBOOL IsLinked() const { return this != m_pNext; }
        T *Next() const { return m_pNext; }
        T *Prev() const { return m_pPrev; }

        void Remove()
        {
            m_pPrev->m_pNext = m_pNext;
            m_pNext->m_pPrev = m_pPrev;
            m_pNext = static_cast<T *>(this);
            m_pPrev = static_cast<T *>(this);
        }

        void InsertAfter(TNode *a_pNode)
        {
            T *pNext = a_pNode->m_pNext;
            m_pPrev = static_cast<T *>(a_pNode);
            m_pNext = pNext;
            pNext->m_pPrev = static_cast<T *>(this);
            a_pNode->m_pNext = static_cast<T *>(this);
        }

        void InsertBefore(TNode *a_pNode)
        {
            m_pNext = static_cast<T *>(a_pNode);
            m_pPrev = a_pNode->m_pPrev;
            m_pPrev->m_pNext = static_cast<T *>(this);
            a_pNode->m_pPrev = static_cast<T *>(this);
        }

        T *m_pNext; // 0x0
        T *m_pPrev; // 0x4
    };

    // A position in the list (OpenBarnyard's T2Iterator). ++ checks for
    // TNULL. The empty destructor and the missing copy constructor give the
    // original's stack slots (src/toshi/TSkeleton.cpp); the prefix ++ is
    // void, because a returned copy takes a stack slot.
    class Iterator {
    public:
        Iterator() { m_pPtr = TNULL; }
        Iterator(T *a_pPtr) { m_pPtr = a_pPtr; }
        ~Iterator() {}

        T *operator->() const { return m_pPtr; }
        operator T *() const { return m_pPtr; }

        void operator++()
        {
            if (m_pPtr)
                m_pPtr = m_pPtr->Next();
        }

        Iterator operator++(TINT)
        {
            Iterator old = m_pPtr;
            if (m_pPtr)
                m_pPtr = m_pPtr->Next();
            return old;
        }

        T *m_pPtr;
    };

    Iterator Begin() const { return Iterator(m_oRoot.m_pNext); }
    Iterator End() const { return Iterator(static_cast<T *>(const_cast<TNode *>(&m_oRoot))); }

    TBOOL IsEmpty() const { return m_oRoot.m_pNext == &m_oRoot; }

    // The first node, TNULL when the list is empty.
    T *Head() const
    {
        if (m_oRoot.m_pNext == &m_oRoot)
            return TNULL;
        return m_oRoot.m_pNext;
    }

    // Unlinks the first node and returns it, or TNULL when the list is
    // empty (PProperties::Sort).
    T *RemoveHead()
    {
        if (!IsEmpty()) {
            T *pNode = m_oRoot.m_pNext;
            pNode->Remove();
            return pNode;
        }
        return TNULL;
    }

    void Push(T *a_pNode) { a_pNode->InsertBefore(&m_oRoot); }
    void PushFront(T *a_pNode) { a_pNode->InsertAfter(&m_oRoot); }
    void Remove(T *a_pNode) { a_pNode->Remove(); }

    // Empties the list (OpenJPOG's only asserts that it is empty):
    // PProperties' destructor inlines this loop, then the root's unlinking
    // TNode destructor.
    ~TQList() { Clear(); }

    // Not !IsEmpty(): that keeps IsLinked's 0/1 value.
    void Clear()
    {
        while (m_oRoot.m_pNext != &m_oRoot)
            m_oRoot.m_pNext->Remove();
    }

    TNode m_oRoot;
};

#endif
