// Unit 0x7F29A5A8-0x7F29ACF0 (split from toshi/TKernelInterface.cpp): the generic
// part of Toshi's red-black tree (OpenBarnyard's T2RedBlackTree.cpp).

#include "toshi/T2RedBlackTree.h"
#include "toshi/TMemory.h"

T2GenericRedBlackTreeNode::T2GenericRedBlackTreeNode()
{
}

T2GenericRedBlackTreeNode::T2GenericRedBlackTreeNode(TINT a_iUnused)
{
    m_iRed = 0;
    m_pParent = this;
    m_pRight = this;
    m_pLeft = this;
}

T2GenericRedBlackTreeNode::~T2GenericRedBlackTreeNode()
{
}

T2GenericRedBlackTree::T2GenericRedBlackTree(T2Allocator *a_pAllocator)
    : m_pAllocator(a_pAllocator)
{
    m_iNumElements = 0;
    m_oRoot.m_iRed = 0;
    m_oRoot.m_pRight = &ms_oNil;
    m_oRoot.m_pLeft = &ms_oNil;
    m_oRoot.m_pParent = &ms_oNil;
}

T2GenericRedBlackTree::~T2GenericRedBlackTree()
{
}

void T2GenericRedBlackTree::LeftRotate(T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pRight = a_pNode->m_pRight;
    a_pNode->m_pRight = pRight->m_pLeft;
    if (pRight->m_pLeft != &ms_oNil)
        pRight->m_pLeft->m_pParent = a_pNode;
    pRight->m_pParent = a_pNode->m_pParent;
    if (a_pNode == a_pNode->m_pParent->m_pLeft)
        a_pNode->m_pParent->m_pLeft = pRight;
    else
        a_pNode->m_pParent->m_pRight = pRight;
    pRight->m_pLeft = a_pNode;
    a_pNode->m_pParent = pRight;
}

void T2GenericRedBlackTree::RightRotate(T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pLeft = a_pNode->m_pLeft;
    a_pNode->m_pLeft = pLeft->m_pRight;
    if (pLeft->m_pRight != &ms_oNil)
        pLeft->m_pRight->m_pParent = a_pNode;
    pLeft->m_pParent = a_pNode->m_pParent;
    if (a_pNode == a_pNode->m_pParent->m_pLeft)
        a_pNode->m_pParent->m_pLeft = pLeft;
    else
        a_pNode->m_pParent->m_pRight = pLeft;
    pLeft->m_pRight = a_pNode;
    a_pNode->m_pParent = pLeft;
}

T2GenericRedBlackTreeNode *T2GenericRedBlackTree::Insert(T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pNode = a_pNode;
    m_iNumElements++;
    T2GenericRedBlackTreeNode *pResult = pNode;
    pResult->m_iRed = 1;

    while (pNode->m_pParent->m_iRed != 0) {
        T2GenericRedBlackTreeNode *pParent = pNode->m_pParent;
        T2GenericRedBlackTreeNode *pGrandParent = pParent->m_pParent;

        if (pParent == pGrandParent->m_pLeft) {
            T2GenericRedBlackTreeNode *pUncle = pGrandParent->m_pRight;
            if (pUncle->m_iRed != 0) {
                pParent->m_iRed = 0;
                pUncle->m_iRed = 0;
                pNode->m_pParent->m_pParent->m_iRed = 1;
                pNode = pNode->m_pParent->m_pParent;
            } else {
                if (pNode == pParent->m_pRight) {
                    pNode = pParent;
                    LeftRotate(pNode);
                }
                pNode->m_pParent->m_iRed = 0;
                pNode->m_pParent->m_pParent->m_iRed = 1;
                RightRotate(pNode->m_pParent->m_pParent);
            }
        } else {
            T2GenericRedBlackTreeNode *pUncle = pGrandParent->m_pLeft;
            if (pUncle->m_iRed != 0) {
                pParent->m_iRed = 0;
                pUncle->m_iRed = 0;
                pNode->m_pParent->m_pParent->m_iRed = 1;
                pNode = pNode->m_pParent->m_pParent;
            } else {
                if (pNode == pParent->m_pLeft) {
                    pNode = pParent;
                    RightRotate(pNode);
                }
                pNode->m_pParent->m_iRed = 0;
                pNode->m_pParent->m_pParent->m_iRed = 1;
                LeftRotate(pNode->m_pParent->m_pParent);
            }
        }
    }

    m_oRoot.m_pLeft->m_iRed = 0;
    return pResult;
}

T2GenericRedBlackTreeNode *T2GenericRedBlackTree::GetSuccessorOf(const T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pNode = a_pNode->m_pRight;

    if (pNode != &ms_oNil) {
        while (pNode->m_pLeft != &ms_oNil)
            pNode = pNode->m_pLeft;
        return pNode;
    }

    pNode = a_pNode->m_pParent;
    while (a_pNode == pNode->m_pRight) {
        a_pNode = pNode;
        pNode = pNode->m_pParent;
    }
    if (pNode->m_pParent == pNode)
        return &ms_oNil;
    return pNode;
}

T2GenericRedBlackTreeNode *T2GenericRedBlackTree::GetFirstNode() const
{
    T2GenericRedBlackTreeNode *pNode = &m_oRoot;
    while (pNode->m_pLeft != &ms_oNil)
        pNode = pNode->m_pLeft;
    return pNode;
}

void T2GenericRedBlackTree::DeleteFixUp(T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pRoot = m_oRoot.m_pLeft;

    while (a_pNode->m_iRed == 0 && pRoot != a_pNode) {
        T2GenericRedBlackTreeNode *pParent = a_pNode->m_pParent;

        if (a_pNode == pParent->m_pLeft) {
            T2GenericRedBlackTreeNode *pSibling = pParent->m_pRight;
            if (pSibling->m_iRed != 0) {
                pSibling->m_iRed = 0;
                a_pNode->m_pParent->m_iRed = 1;
                LeftRotate(a_pNode->m_pParent);
                pSibling = a_pNode->m_pParent->m_pRight;
            }
            if (pSibling->m_pRight->m_iRed == 0 && pSibling->m_pLeft->m_iRed == 0) {
                pSibling->m_iRed = 1;
                a_pNode = a_pNode->m_pParent;
            } else {
                if (pSibling->m_pRight->m_iRed == 0) {
                    pSibling->m_pLeft->m_iRed = 0;
                    pSibling->m_iRed = 1;
                    RightRotate(pSibling);
                    pSibling = a_pNode->m_pParent->m_pRight;
                }
                pSibling->m_iRed = a_pNode->m_pParent->m_iRed;
                a_pNode->m_pParent->m_iRed = 0;
                pSibling->m_pRight->m_iRed = 0;
                LeftRotate(a_pNode->m_pParent);
                a_pNode = pRoot;
            }
        } else {
            T2GenericRedBlackTreeNode *pSibling = pParent->m_pLeft;
            if (pSibling->m_iRed != 0) {
                pSibling->m_iRed = 0;
                a_pNode->m_pParent->m_iRed = 1;
                RightRotate(a_pNode->m_pParent);
                pSibling = a_pNode->m_pParent->m_pLeft;
            }
            if (pSibling->m_pRight->m_iRed == 0 && pSibling->m_pLeft->m_iRed == 0) {
                pSibling->m_iRed = 1;
                a_pNode = a_pNode->m_pParent;
            } else {
                if (pSibling->m_pLeft->m_iRed == 0) {
                    pSibling->m_pRight->m_iRed = 0;
                    pSibling->m_iRed = 1;
                    LeftRotate(pSibling);
                    pSibling = a_pNode->m_pParent->m_pLeft;
                }
                pSibling->m_iRed = a_pNode->m_pParent->m_iRed;
                a_pNode->m_pParent->m_iRed = 0;
                pSibling->m_pLeft->m_iRed = 0;
                RightRotate(a_pNode->m_pParent);
                a_pNode = pRoot;
            }
        }
    }

    a_pNode->m_iRed = 0;
}

T2GenericRedBlackTreeNode *T2GenericRedBlackTree::DeleteNode(T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pRemoved;
    if (a_pNode->m_pLeft != &ms_oNil && a_pNode->m_pRight != &ms_oNil)
        pRemoved = GetSuccessorOf(a_pNode);
    else
        pRemoved = a_pNode;

    T2GenericRedBlackTreeNode *pChild = pRemoved->m_pLeft != &ms_oNil ? pRemoved->m_pLeft : pRemoved->m_pRight;

    T2GenericRedBlackTreeNode *pParent = pRemoved->m_pParent;
    pChild->m_pParent = pParent;
    if (&m_oRoot == pParent) {
        m_oRoot.m_pLeft = pChild;
    } else {
        pParent = pRemoved->m_pParent;
        if (pRemoved == pParent->m_pLeft)
            pParent->m_pLeft = pChild;
        else
            pParent->m_pRight = pChild;
    }

    if (pRemoved != a_pNode) {
        pRemoved->m_pLeft = a_pNode->m_pLeft;
        pRemoved->m_pRight = a_pNode->m_pRight;
        pRemoved->m_pParent = a_pNode->m_pParent;
        a_pNode->m_pLeft->m_pParent = a_pNode->m_pRight->m_pParent = pRemoved;
        pParent = a_pNode->m_pParent;
        if (a_pNode == pParent->m_pLeft)
            pParent->m_pLeft = pRemoved;
        else
            pParent->m_pRight = pRemoved;

        if (pRemoved->m_iRed == 0) {
            pRemoved->m_iRed = a_pNode->m_iRed;
            DeleteFixUp(pChild);
        } else {
            pRemoved->m_iRed = a_pNode->m_iRed;
        }
        m_iNumElements--;
        return a_pNode;
    }

    if (pRemoved->m_iRed == 0)
        DeleteFixUp(pChild);
    m_iNumElements--;
    return pRemoved;
}

T2GenericRedBlackTreeNode T2GenericRedBlackTree::ms_oNil(0);
