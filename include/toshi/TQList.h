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

        void InsertBefore(TNode *a_pNode)
        {
            m_pNext = static_cast<T *>(a_pNode);
            m_pPrev = a_pNode->m_pPrev;
            a_pNode->m_pPrev = static_cast<T *>(this);
            m_pPrev->m_pNext = static_cast<T *>(this);
        }

        T *m_pNext; // 0x0
        T *m_pPrev; // 0x4
    };

    TBOOL IsEmpty() const { return !m_oRoot.IsLinked(); }

    void Push(T *a_pNode) { a_pNode->InsertBefore(&m_oRoot); }
    void Remove(T *a_pNode) { a_pNode->Remove(); }

    ~TQList() {}

    // Not !IsEmpty(): that keeps IsLinked's 0/1 value.
    void Clear()
    {
        while (m_oRoot.m_pNext != &m_oRoot)
            m_oRoot.m_pNext->Remove();
    }

    TNode m_oRoot;
};

#endif
