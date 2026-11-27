#ifndef TOSHI_TNODETREE_H
#define TOSHI_TNODETREE_H

#include "toshi/Defines.h"

// Toshi's tree of nodes (as in OpenJPOG and OpenBarnyard): each node knows
// its tree, its parent, its first child and its siblings (a ring). Only
// what the game's code uses so far is written here.
template <class T>
class TNodeTree {
public:
    class TNode {
    public:
        TNode()
        {
            m_Parent = TNULL;
            m_Child = TNULL;
            m_Next = (T *)this;
            m_Prev = (T *)this;
            m_Tree = TNULL;
        }

        TBOOL IsLinked() const { return m_Tree != TNULL; }
        T *Parent() const { return m_Parent; }
        T *Next() const { return m_Next; }
        T *Prev() const { return m_Prev; }
        TNodeTree<T> *Tree() const { return m_Tree; }
        T *Child() const { return m_Child; }

        TNodeTree<T> *m_Tree; // 0x0
        T *m_Next;            // 0x4
        T *m_Prev;            // 0x8
        T *m_Parent;          // 0xC
        T *m_Child;           // 0x10
    };

    T *GetRoot() { return (T *)(&m_Root); }

    // Inserts the node as the last child of a_pParentNode.
    void Insert(T *a_pParentNode, T *a_pSourceNode)
    {
        Remove(*a_pSourceNode, TFALSE);
        T *pFirstAttached = a_pParentNode->Child();
        if (pFirstAttached != TNULL) {
            T *pLastAttached = pFirstAttached->Prev();
            pLastAttached->m_Next = a_pSourceNode;
            pFirstAttached->m_Prev = a_pSourceNode;
            a_pSourceNode->m_Next = pFirstAttached;
            a_pSourceNode->m_Prev = pLastAttached;
        } else {
            a_pParentNode->m_Child = a_pSourceNode;
        }
        a_pSourceNode->m_Tree = this;
        a_pSourceNode->m_Parent = a_pParentNode;
        m_Count += 1;
    }

    // Takes the node out of the tree. OpenBarnyard's also moves the
    // children to the parent when a_bFlag is set; that code isn't known
    // here yet. Unlike OpenBarnyard's, the parent is read after the count.
    T *Remove(T &node, TBOOL flag = TFALSE)
    {
        TNodeTree<T> *nodeRoot = node.Tree();
        if (nodeRoot != TNULL) {
            if (nodeRoot != this)
                return &node;
            m_Count -= 1;
        }
        T *nodeParent = node.m_Parent;
        if (nodeParent != TNULL) {
            if (nodeParent->Child() == &node) {
                if (node.Next() == &node)
                    nodeParent->m_Child = TNULL;
                else
                    nodeParent->m_Child = node.Next();
            }
            node.m_Parent = TNULL;
        }
        node.m_Prev->m_Next = node.m_Next;
        node.m_Next->m_Prev = node.m_Prev;
        // Matched only with this store through a TNode pointer (the
        // original's code stores m_Next through the node's base address).
        TNode *pNode = &node;
        pNode->m_Next = &node;
        node.m_Prev = &node;
        node.m_Tree = TNULL;
        return &node;
    }

    T *Remove(T *node, TBOOL flag = TFALSE) { return Remove(*node, flag); }

    TNode m_Root;  // 0x0
    TINT m_Count;  // 0x14
};

#endif
