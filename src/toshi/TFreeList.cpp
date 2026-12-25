// Unit 0x7F28E91C-0x7F28EBC8 (split from toshi/TBoundingBox.cpp): Toshi's free
// list (OpenJPOG's TFreeList.cpp without the free counts), with a global chain
// of every list.

#include <new>
#include "toshi/TFreeList.h"
#include "toshi/TMemory.h"

TFreeList *TFreeList::ms_pLastList = TNULL;

void TFreeList::PreallocateAll()
{
    for (TFreeList *pList = ms_pLastList; pList; pList = pList->m_pPrevList)
        pList->SetCapacity(pList->m_iCapacity);
}

void TFreeList::DeinitialiseAll()
{
    for (TFreeList *pList = ms_pLastList; pList; pList = pList->m_pPrevList)
        pList->FreeChunks();
}

TFreeList::TFreeList(TUINT a_uiItemSize, TINT a_iInitialSize, TINT a_iGrowSize, const TCHAR *a_szName)
{
    m_uiItemSize = a_uiItemSize;
    m_iCapacity = 0;
    m_pFreeHead = TNULL;
    m_pBlocks = TNULL;
    m_iGrowSize = a_iGrowSize;
    if (m_iGrowSize < 0)
        m_iGrowSize = 8;
    m_iCapacity = a_iInitialSize;
    m_pPrevList = ms_pLastList;
    ms_pLastList = this;
}

TFreeList::~TFreeList()
{
}

void TFreeList::FreeChunks()
{
    while (m_pBlocks) {
        Node *pBlock = m_pBlocks;
        m_pBlocks = pBlock->m_pNext;
        TFree(pBlock);
    }
}

void *TFreeList::New(TUINT a_uiSize)
{
    if (a_uiSize != m_uiItemSize)
        return TMalloc(a_uiSize, TNULL, TNULL, -1);

    Node *pNode = m_pFreeHead;
    if (pNode == TNULL)
        return Allocate(m_iGrowSize, a_uiSize);
    m_pFreeHead = pNode->m_pNext;
    return pNode;
}

void TFreeList::Delete(void *a_pData)
{
    Node *pNode = (Node *)a_pData;
    if (m_pFreeHead == TNULL) {
        m_pFreeHead = pNode;
        pNode->m_pNext = TNULL;
    } else {
        pNode->m_pNext = m_pFreeHead;
        m_pFreeHead = pNode;
    }
}

void TFreeList::SetCapacity(TINT a_iCapacity)
{
    if (m_iCapacity >= a_iCapacity)
        return;
    Node *pNode = Allocate(a_iCapacity - m_iCapacity, m_uiItemSize);
    pNode->m_pNext = m_pFreeHead;
    m_pFreeHead = pNode;
}

TFreeList::Node *TFreeList::Allocate(TINT a_iNumber, TUINT a_uiSize)
{
    m_iCapacity += a_iNumber;
    Node *pBlock = (Node *)TMalloc(a_iNumber * a_uiSize + sizeof(Node), TNULL, TNULL, -1);
    pBlock->m_pNext = m_pBlocks;
    m_pBlocks = pBlock;

    Node *pData = pBlock + 1;
    Node *pNext = TNULL;
    for (TINT i = 0; i < a_iNumber - 1; i++) {
        pData->m_pNext = pNext;
        pNext = pData;
        pData = (Node *)((TUINT8 *)pData + a_uiSize);
    }
    m_pFreeHead = pNext;
    return pData;
}
