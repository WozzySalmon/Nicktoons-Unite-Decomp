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
    TBOOL IsEmpty() const { return Begin() == End(); }

    Node *FindNodeBefore(Node *a_pNode);
    void PushBack(Node *a_pNode);
    Node *PopFront();
    Node *PopBack();
    // Links a_pNode in before a_pWhere. Not in OpenBarnyard; the name is
    // made up.
    void InsertBefore(Node *a_pWhere, Node *a_pNode);
    Node *Erase(Node *a_pFrom, Node *a_pTo);
    void Clear();
    TUINT Size() const;

    mutable Node m_oRoot; // 0x0
};

// The typed list (OpenBarnyard's T2SList<T>): T derives from
// T2GenericSList::Node. Its iterator holds the node pointer and converts it
// to T * when used (a null test, then the node's offset in T), like
// T2DList's.
template <class T>
class T2SList : public T2GenericSList {
public:
    class Node : public T2GenericSList::Node {};

    class Iterator {
    public:
        Iterator() : m_pNode(TNULL) {}
        Iterator(T2GenericSList::Node *a_pNode) : m_pNode(a_pNode) {}
        ~Iterator() {}

        T *operator->() const { return static_cast<T *>(m_pNode); }
        operator T *() const { return static_cast<T *>(m_pNode); }
        TBOOL operator!=(const Iterator &a_rOther) const { return m_pNode != a_rOther.m_pNode; }
        void operator++(int) { m_pNode = m_pNode->Next(); }

        T2GenericSList::Node *m_pNode; // 0x0
    };

    // By value, as in OpenToshi: the iterator End() returns is destroyed in a
    // loop's test, which leaves a zero there (AModelManager's job loop).
    Iterator Begin() const { return Iterator(T2GenericSList::Begin()); }
    Iterator End() const { return Iterator(T2GenericSList::End()); }
    // Typed, as in OpenToshi (AAINetwork's path searches need them: through
    // these inlines the list's address stays out of its cleanup loops).
    T *PopBack() { return static_cast<T *>(T2GenericSList::PopBack()); }
    T *PopFront() { return static_cast<T *>(T2GenericSList::PopFront()); }
    void PushBack(T2GenericSList::Node *a_pNode) { T2GenericSList::PushBack(a_pNode); }

    // OpenBarnyard's: the list is cleared when it goes (AAINetwork).
    ~T2SList() { Clear(); }

    // Deletes every node (AAINetwork).
    void DeleteAll()
    {
        while (!IsEmpty())
            delete static_cast<T *>(PopFront());
    }

    // Unlinks the node at a_oIt (AAINetwork). It hides the base's
    // Erase(Node *, Node *): call that one as T2GenericSList::Erase.
    T2GenericSList::Node *Erase(Iterator a_oIt)
    {
        T *pNext = static_cast<T *>(static_cast<T *>(a_oIt)->Next());
        return T2GenericSList::Erase(a_oIt.m_pNode, pNext);
    }
};

#endif
