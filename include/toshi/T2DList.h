#ifndef TOSHI_T2DLIST_H
#define TOSHI_T2DLIST_H

#include "toshi/Defines.h"

// Toshi's intrusive doubly linked list (names as in OpenBarnyard). The list
// holds a root node; an empty list's root points at itself.
class T2GenericDList {
public:
    class Node {
    public:
        Node() : m_pNext(this), m_pPrev(this) {}

        void InsertAfter(Node *a_pInsertAfter)
        {
            m_pPrev = a_pInsertAfter;
            m_pNext = a_pInsertAfter->m_pNext;
            a_pInsertAfter->m_pNext = this;
            m_pNext->m_pPrev = this;
        }
        void Remove()
        {
            m_pPrev->m_pNext = m_pNext;
            m_pNext->m_pPrev = m_pPrev;
            m_pNext = this;
            m_pPrev = this;
        }

        Node *m_pNext; // 0x0
        Node *m_pPrev; // 0x4
    };

    T2GenericDList() {}
    ~T2GenericDList() { Clear(); }

    // Unlinks every node (out of line, in game/Unk7F28DF4C.cpp).
    void Clear() __asm__("fn_7F28E64C");

    Node *Begin() const { return m_oRoot.m_pNext; }
    Node *End() const { return const_cast<Node *>(&m_oRoot); }
    void PushFront(Node *a_pNode) { a_pNode->InsertAfter(&m_oRoot); }

    Node m_oRoot; // 0x0
};

template <class T>
class T2DList : public T2GenericDList {
public:
    T *Begin() const { return static_cast<T *>(m_oRoot.m_pNext); }
    Node *End() const { return const_cast<Node *>(&m_oRoot); }
};

#endif
