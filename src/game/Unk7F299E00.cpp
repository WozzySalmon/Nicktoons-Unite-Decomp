// Unit 0x7F299E00-0x7F299EC0: an out-of-line doubly linked list, the same as
// OpenBarnyard's T2GenericDList (inline there; the class name is a guess).
// The four units 0x7F299E00-0x7F29A5A8 were the end of the old
// game/Unk7F29999C.cpp; each has its own "bad_alloc" in .rodata.

#include <new>
#include "toshi/Defines.h"

class T2GenericDList {
public:
    class Node {
    public:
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

void T2GenericDList::Node::InsertBefore(Node *a_pInsertBefore)
{
    m_pNext = a_pInsertBefore;
    m_pPrev = a_pInsertBefore->m_pPrev;
    a_pInsertBefore->m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void T2GenericDList::Node::InsertAfter(Node *a_pInsertAfter)
{
    m_pPrev = a_pInsertAfter;
    m_pNext = a_pInsertAfter->m_pNext;
    a_pInsertAfter->m_pNext = this;
    m_pNext->m_pPrev = this;
}

void T2GenericDList::Node::Remove()
{
    m_pPrev->m_pNext = m_pNext;
    m_pNext->m_pPrev = m_pPrev;
    m_pNext = this;
    m_pPrev = this;
}

void T2GenericDList::Clear()
{
    for (Node *pNode = m_oRoot.m_pNext; pNode != &m_oRoot; pNode = m_oRoot.m_pNext)
        pNode->Remove();
}

TUINT T2GenericDList::Size() const
{
    TUINT uiSize = 0;
    for (Node *pNode = m_oRoot.m_pNext; pNode != &m_oRoot; pNode = pNode->m_pNext)
        uiSize++;
    return uiSize;
}

