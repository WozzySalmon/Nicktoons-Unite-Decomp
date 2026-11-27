// Unit 0x7F29ACF0-0x7F29AEA0: T2GenericSList (include/toshi/T2SList.h), as
// in OpenBarnyard but out of line. The file has no data (it doesn't include
// <new>, so no "bad_alloc" either).

#include "toshi/T2SList.h"

void T2GenericSList::Node::InsertAfter(Node *a_pNode)
{
    m_pNext = a_pNode->m_pNext;
    a_pNode->m_pNext = this;
}

T2GenericSList::Node *T2GenericSList::FindNodeBefore(Node *a_pNode)
{
    Node *pResult = End();
    for (Node *pIt = Begin(); pIt != a_pNode; pIt = pIt->Next())
        pResult = pIt;
    return pResult;
}

void T2GenericSList::PushBack(Node *a_pNode)
{
    Node *pBack = End();
    for (Node *pIt = Begin(); pIt != End(); pIt = pIt->Next())
        pBack = pIt;
    a_pNode->InsertAfter(pBack);
}

T2GenericSList::Node *T2GenericSList::PopFront()
{
    Node *pNode = m_oRoot.m_pNext;
    m_oRoot.m_pNext = pNode->m_pNext;
    pNode->m_pNext = pNode;
    return pNode;
}

T2GenericSList::Node *T2GenericSList::PopBack()
{
    Node *pBefore = &m_oRoot;
    Node *pBack = m_oRoot.m_pNext;
    while (pBack->m_pNext != &m_oRoot) {
        pBefore = pBack;
        pBack = pBack->m_pNext;
    }
    pBefore->m_pNext = pBack->m_pNext;
    pBack->m_pNext = pBack;
    return pBack;
}

void T2GenericSList::InsertBefore(Node *a_pWhere, Node *a_pNode)
{
    Node *pBefore = FindNodeBefore(a_pWhere);
    a_pNode->m_pNext = a_pWhere;
    pBefore->m_pNext = a_pNode;
}

T2GenericSList::Node *T2GenericSList::Erase(Node *a_pFrom, Node *a_pTo)
{
    Node *pBefore = FindNodeBefore(a_pFrom);
    // A separate local: with a_pFrom itself the two pointers swap registers.
    Node *pNode = a_pFrom;
    while (pNode != a_pTo) {
        Node *pNext = pNode->m_pNext;
        pNode->m_pNext = pNode;
        pNode = pNext;
    }
    pBefore->m_pNext = a_pTo;
    return a_pTo;
}

void T2GenericSList::Clear()
{
    Node *pNode = Begin();
    while (pNode != End()) {
        Node *pNext = pNode->Next();
        pNode->m_pNext = pNode;
        pNode = pNext;
    }
    m_oRoot.m_pNext = &m_oRoot;
}

TUINT T2GenericSList::Size() const
{
    TUINT uiSize = 0;
    for (Node *pIt = Begin(); pIt != End(); pIt = pIt->Next())
        uiSize++;
    return uiSize;
}
