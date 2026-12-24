#ifndef TOSHI_T2DLIST_H
#define TOSHI_T2DLIST_H

#include "toshi/Defines.h"
#include "toshi/T2Allocator.h"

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

        void InsertBefore(Node *a_pInsertBefore) __asm__("InsertBefore__Q214T2GenericDList4NodePQ214T2GenericDList4Node");
        void InsertAfter(Node *a_pInsertAfter) __asm__("InsertAfter__Q214T2GenericDList4NodePQ214T2GenericDList4Node");
        void Remove() __asm__("Remove__Q214T2GenericDList4Node");

        Node *m_pNext; // 0x0
        Node *m_pPrev; // 0x4
    };

    // Out of line (game/Unk7F00FBB4.cpp), with OpenToshi/T2DList.h's names.
    TBOOL IsEmpty() const;
    void PushBack(Node *a_pNode);
    Node *PopFront();
    Node *PopBack();

    // Unlinks every node.
    void Clear();
    TUINT Size() const;

    Node m_oRoot; // 0x0
};

// The typed list: T derives from T2GenericDList::Node. Unlike OpenBarnyard's,
// the iterator keeps the node, not the T (AGameState's loops convert it at
// each use). The list's functions are defined outside the class body, so
// they are template copies (-frepo, docs/prodg_notes.md): AGameState's unit
// holds T2DList<AGameState>'s. The iterator has no copy constructor of its
// own: Begin and End return it like a plain 4-byte struct.
template <class T>
class T2DList : public T2GenericDList {
public:
    // The typed node (OpenToshi's T2DList<T>::Node): no data of its own.
    class Node : public T2GenericDList::Node {};

    // Empty, as in OpenBarnyard (it only asserts that the list is empty):
    // a local list then takes its stack slot where it is declared
    // (AAINetwork::BuildSegments).
    ~T2DList() {}

    class Iterator {
    public:
        Iterator() : m_pNode(TNULL) {}
        Iterator(T2GenericDList::Node *a_pNode) : m_pNode(a_pNode) {}
        Iterator(T *a_pItem) : m_pNode(a_pItem) {}
        Iterator(const T2DList *a_pList);
        // Empty, but it makes an iterator variable take its stack slot
        // where it is declared, before the temporaries Begin and End
        // return (AGameState's loops).
        ~Iterator() {}

        T *operator->() const { return static_cast<T *>(m_pNode); }
        operator T *() const { return static_cast<T *>(m_pNode); }
        TBOOL operator!=(const Iterator &a_rOther) const { return m_pNode != a_rOther.m_pNode; }
        // Both increments, as in OpenToshi's T2Iterator. The postfix one
        // returns the old position: unused, it still leaves a store of the
        // old node to a stack temporary (AEnemyBehaviour's slot 41 has it;
        // the other loops use ++it).
        Iterator &operator++()
        {
            m_pNode = m_pNode->m_pNext;
            return *this;
        }
        Iterator operator++(int)
        {
            Iterator itOld = *this;
            m_pNode = m_pNode->m_pNext;
            return itOld;
        }

        T2GenericDList::Node *m_pNode; // 0x0
    };

    TBOOL IsEmpty() const;
    TUINT Size() const;
    Iterator Begin() const;
    Iterator End() const;
    T *PopFront();
    T *PopBack();
    T *Front() const;
    T *Back() const;
    // Removes a_rIterator's node and returns the following one.
    Iterator Erase(Iterator &a_rIterator);
    // Deletes every element (virtual destructor).
    void DeleteAll();
    // Gives every element back to a_pAllocator (the sound manager's pools).
    void DeleteAll(T2Allocator *a_pAllocator);
    void PushBack(T *a_pItem);
    // The original has out-of-line copies of these in the AAINavigator unit.
    Iterator InsertAfter(const Iterator &a_itWhere, T *a_pItem);
    Iterator InsertBefore(const Iterator &a_itWhere, T *a_pItem);
    // An iterator at a_pItem, returned by value (its callers have the
    // by-value call's crclr). The AAINavigator unit has the only copy
    // (0x7F1BD934); the name is not known.
    Iterator Unk7F1BD934(T *a_pItem) const;
    // Inserts a_pItem after the root (AModelLoader's copies, whose
    // callers pass only the item).
    void InsertAfter(T *a_pItem);
    // Empties the list without deleting the items (T2GenericDList::Clear).
    // AModelLoader's unit has the only copy (0x7F05EC1C); the name is not
    // known.
    void Unk7F05EC1C();
};

template <class T>
T2DList<T>::Iterator::Iterator(const T2DList *a_pList)
    : m_pNode(a_pList->m_oRoot.m_pNext)
{
}

template <class T>
typename T2DList<T>::Iterator T2DList<T>::Unk7F1BD934(T *a_pItem) const
{
    return Iterator(a_pItem);
}

template <class T>
TBOOL T2DList<T>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <class T>
T *T2DList<T>::PopFront()
{
    T *pItem = static_cast<T *>(m_oRoot.m_pNext);
    pItem->Remove();
    return pItem;
}

template <class T>
TUINT T2DList<T>::Size() const
{
    return T2GenericDList::Size();
}

template <class T>
T *T2DList<T>::Front() const
{
    return static_cast<T *>(m_oRoot.m_pNext);
}

template <class T>
T *T2DList<T>::Back() const
{
    return static_cast<T *>(m_oRoot.m_pPrev);
}

template <class T>
T *T2DList<T>::PopBack()
{
    T *pItem = static_cast<T *>(m_oRoot.m_pPrev);
    pItem->Remove();
    return pItem;
}

template <class T>
typename T2DList<T>::Iterator T2DList<T>::Erase(Iterator &a_rIterator)
{
    Iterator itNext(a_rIterator.m_pNode);
    ++itNext;
    a_rIterator.m_pNode->Remove();
    return itNext;
}

template <class T>
void T2DList<T>::DeleteAll()
{
    while (!IsEmpty())
        delete PopFront();
}

template <class T>
typename T2DList<T>::Iterator T2DList<T>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <class T>
typename T2DList<T>::Iterator T2DList<T>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <class T>
typename T2DList<T>::Iterator T2DList<T>::InsertAfter(const Iterator &a_itWhere, T *a_pItem)
{
    a_pItem->InsertAfter(a_itWhere.m_pNode);
    return Iterator(a_pItem);
}

template <class T>
void T2DList<T>::InsertAfter(T *a_pItem)
{
    a_pItem->InsertAfter(&m_oRoot);
}

template <class T>
void T2DList<T>::Unk7F05EC1C()
{
    T2GenericDList::Clear();
}

template <class T>
void T2DList<T>::DeleteAll(T2Allocator *a_pAllocator)
{
    while (!IsEmpty())
        a_pAllocator->Delete(PopFront());
}

// The root goes through T * on its way to InsertBefore (the original tests
// it for 4, the T * of a null pointer).
template <class T>
void T2DList<T>::PushBack(T *a_pItem)
{
    T *pRoot = static_cast<T *>(&m_oRoot);
    a_pItem->InsertBefore(pRoot);
}

template <class T>
typename T2DList<T>::Iterator T2DList<T>::InsertBefore(const Iterator &a_itWhere, T *a_pItem)
{
    a_pItem->InsertBefore(a_itWhere.m_pNode);
    return Iterator(a_pItem);
}

#endif
