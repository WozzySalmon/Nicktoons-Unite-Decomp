#ifndef TOSHI_T2REDBLACKTREE_H
#define TOSHI_T2REDBLACKTREE_H

#include <new>
#include "toshi/T2Allocator.h"

// Toshi's red-black tree (names as in OpenBarnyard). The generic part is out of
// line, in src/toshi/T2RedBlackTree.cpp. Unlike OpenBarnyard's, the node's
// constructor is out of line and empty, and both classes have out-of-line
// destructors.
class T2GenericRedBlackTreeNode {
public:
    T2GenericRedBlackTreeNode();
    // Makes the node point at itself (ms_oNil). The game passes 0; the
    // argument's type and the name are unknown.
    T2GenericRedBlackTreeNode(TINT a_iUnused) __asm__("fn_7F29A5AC");
    ~T2GenericRedBlackTreeNode();

    TINT m_iRed;                         // 0x0
    T2GenericRedBlackTreeNode *m_pLeft;  // 0x4
    T2GenericRedBlackTreeNode *m_pRight; // 0x8
    T2GenericRedBlackTreeNode *m_pParent; // 0xC
};

class T2GenericRedBlackTree {
public:
    // For wrappers whose allocator is supplied by a later placement new.
    T2GenericRedBlackTree() {}
    T2GenericRedBlackTree(T2Allocator *a_pAllocator);
    ~T2GenericRedBlackTree();

    void LeftRotate(T2GenericRedBlackTreeNode *a_pNode);
    void RightRotate(T2GenericRedBlackTreeNode *a_pNode);
    T2GenericRedBlackTreeNode *Insert(T2GenericRedBlackTreeNode *a_pNode);
    static T2GenericRedBlackTreeNode *GetSuccessorOf(const T2GenericRedBlackTreeNode *a_pNode);
    T2GenericRedBlackTreeNode *GetFirstNode() const;
    void DeleteFixUp(T2GenericRedBlackTreeNode *a_pNode);
    T2GenericRedBlackTreeNode *DeleteNode(T2GenericRedBlackTreeNode *a_pNode);

    // How many nodes the tree has. The game has one copy per map type, the
    // first one (at fn_7F0062E4) is called by every user in this game.
    TINT GetNumElements() const __asm__("fn_7F0062E4");

    static T2GenericRedBlackTreeNode ms_oNil;

    T2Allocator *m_pAllocator;                  // 0x0
    mutable T2GenericRedBlackTreeNode m_oRoot;  // 0x4
    TINT m_iNumElements;                        // 0x14
};

template <class T>
class T2RedBlackTreeNode : public T2GenericRedBlackTreeNode {
public:
    T2RedBlackTreeNode(const T &a_rValue) : m_Value(a_rValue) {}

    T m_Value; // 0x10
};

// C has a static Compare of two T (<0, 0, >0); each node is compared once.
template <class T, class C>
class T2RedBlackTree : public T2GenericRedBlackTree {
public:
    typedef T2RedBlackTreeNode<T> Node;

    class Iterator {
    public:
        Iterator() : m_pNode(TNULL) {}
        Iterator(Node *a_pNode) : m_pNode(a_pNode) {}
        // A copy constructor of its own: calls to functions returning an
        // Iterator then have no crclr (it isn't returned as a C struct).
        Iterator(const Iterator &a_rOther) : m_pNode(a_rOther.m_pNode) {}
        Node *GetNode() const { return m_pNode; }
        T *GetValue() const { return &m_pNode->m_Value; }
        T *operator->() const { return &m_pNode->m_Value; }
        TBOOL operator==(const Iterator &a_rOther) const { return m_pNode == a_rOther.m_pNode; }
        TBOOL operator!=(const Iterator &a_rOther) const { return m_pNode != a_rOther.m_pNode; }
        Iterator &operator++()
        {
            m_pNode = static_cast<Node *>(GetSuccessorOf(m_pNode));
            return *this;
        }
        Iterator operator++(TINT)
        {
            Iterator oOld = *this;
            m_pNode = static_cast<Node *>(GetSuccessorOf(m_pNode));
            return oOld;
        }

        Node *m_pNode;
    };

    T2RedBlackTree(T2Allocator *a_pAllocator);
    ~T2RedBlackTree();

    Iterator Begin() { return Iterator(static_cast<Node *>(GetFirstNode())); }
    Iterator End() { return Iterator(static_cast<Node *>(&m_oRoot)); }

    void Delete(Node *a_pNode)
    {
        Node *pNode = static_cast<Node *>(DeleteNode(a_pNode));
        m_pAllocator->Delete(pNode);
    }

    void DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd);
    void Clear();

    Iterator Insert(const T &a_rValue);

    // Removes every node in [a_rpFirst, a_rpLast). Defined where the
    // instantiating unit can write it out of line.
    void Erase(Node *&a_rpFirst, Node *&a_rpLast);

    Iterator FindLast(T a_rValue) const
    {
        Node *pNode = static_cast<Node *>(m_oRoot.m_pLeft);
        while (pNode != &ms_oNil) {
            TINT iCmp = C::Compare(pNode->m_Value, a_rValue);
            if (iCmp == 0) {
                while (pNode->m_pLeft != &ms_oNil &&
                       C::Compare(static_cast<Node *>(pNode->m_pLeft)->m_Value, a_rValue) == 0)
                    pNode = static_cast<Node *>(pNode->m_pLeft);
                Iterator it(pNode);
                return it;
            }
            pNode = static_cast<Node *>(iCmp > 0 ? pNode->m_pLeft : pNode->m_pRight);
        }
        return static_cast<Node *>(&m_oRoot);
    }
};

template <class T, class C>
T2RedBlackTree<T, C>::T2RedBlackTree(T2Allocator *a_pAllocator) : T2GenericRedBlackTree(a_pAllocator)
{
}

template <class T, class C>
T2RedBlackTree<T, C>::~T2RedBlackTree()
{
}

template <class T, class C>
void T2RedBlackTree<T, C>::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.GetNode();
        ++it;
        Delete(pNode);
    }
}

template <class T, class C>
void T2RedBlackTree<T, C>::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    DeleteNodes(&it, &end);
}

template <class T, class C>
typename T2RedBlackTree<T, C>::Iterator T2RedBlackTree<T, C>::Insert(const T &a_rValue)
{
    Node *pNode = m_pAllocator->template New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        if (C::Compare(pCurrent->m_Value, a_rValue) > 0)
            pCurrent = static_cast<Node *>(pCurrent->m_pLeft);
        else
            pCurrent = static_cast<Node *>(pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || C::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

#endif
