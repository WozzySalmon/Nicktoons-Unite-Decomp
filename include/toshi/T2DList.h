#ifndef TOSHI_T2DLIST_H
#define TOSHI_T2DLIST_H

#include "toshi/Defines.h"

// Toshi's other doubly linked list, OpenBarnyard's T2GenericDList (inline
// there). The node's insert and remove functions and two of the list's are
// out of line here, in src/game/Unk7F299E00.cpp; the constructor and
// IsLinked are inline, as in OpenBarnyard. OpenBarnyard's classes in such
// lists derive from T2DList<T>::Node, a typed wrapper of Node.
class T2GenericDList {
public:
    class Node {
    public:
        Node() : m_pNext(this), m_pPrev(this) {}

        TBOOL IsLinked() const { return m_pNext != this; }

        void InsertBefore(Node *a_pInsertBefore) __asm__("fn_7F299E00");
        void InsertAfter(Node *a_pInsertAfter) __asm__("fn_7F299E1C");
        void Remove() __asm__("fn_7F299E38");

        Node *m_pNext; // 0x0
        Node *m_pPrev; // 0x4
    };

    // Unlinks every node.
    void Clear() __asm__("fn_7F299E5C");
    TUINT Size() const __asm__("fn_7F299E98");

    Node m_oRoot; // 0x0
};

#endif
