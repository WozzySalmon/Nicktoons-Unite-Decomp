// Unit 0x7F28E64C-0x7F28E724 (split from game/TLoadingCallback.cpp): the out-of-line
// functions of Toshi's linked lists (OpenBarnyard's TDList.cpp).

#include <new>
#include "toshi/TDList.h"

void TGenericDList::RemoveAll()
{
    TNode *pNode = m_oRoot.m_pNext;
    while (pNode != &m_oRoot) {
        pNode->Remove();
        pNode = m_oRoot.m_pNext;
    }
}

void TGenericPriList::Insert(TNode *a_pNode)
{
    TNode *pCurNode;
    if (a_pNode->m_iPriority < 0) {
        for (pCurNode = static_cast<TNode *>(m_oRoot.m_pNext);
             pCurNode != &m_oRoot && a_pNode->m_iPriority >= pCurNode->m_iPriority; pCurNode = pCurNode->Next()) {
        }
        a_pNode->InsertBefore(pCurNode);
    } else {
        for (pCurNode = static_cast<TNode *>(m_oRoot.m_pPrev);
             pCurNode != &m_oRoot && a_pNode->m_iPriority < pCurNode->m_iPriority; pCurNode = pCurNode->Prev()) {
        }
        a_pNode->InsertAfter(pCurNode);
    }
}
