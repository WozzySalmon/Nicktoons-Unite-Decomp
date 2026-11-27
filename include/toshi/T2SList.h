#ifndef TOSHI_T2SLIST_H
#define TOSHI_T2SLIST_H

#include "toshi/Defines.h"

// Toshi's singly linked circular list (OpenBarnyard's T2GenericSList): the
// root is a node, and an unlinked node points at itself. Here its functions
// are out of line; the code is in src/toshi/T2SList.cpp, in the order of
// the declarations below.
class T2GenericSList {
public:
    class Node {
    public:
        Node() { m_pNext = this; }

        Node *Next() const { return m_pNext; }
        void InsertAfter(Node *a_pNode);

        Node *m_pNext; // 0x0
    };

    T2GenericSList() {}

    Node *Begin() const { return m_oRoot.m_pNext; }
    Node *End() const { return &m_oRoot; }

    Node *FindNodeBefore(Node *a_pNode);
    void PushBack(Node *a_pNode);
    Node *PopFront();
    Node *PopBack();
    // Links a_pNode in before a_pWhere. Not in OpenBarnyard; the name is
    // made up.
    void InsertBefore(Node *a_pWhere, Node *a_pNode) __asm__("fn_7F29ADC4");
    Node *Erase(Node *a_pFrom, Node *a_pTo);
    void Clear();
    TUINT Size() const;

    mutable Node m_oRoot; // 0x0
};

#endif
