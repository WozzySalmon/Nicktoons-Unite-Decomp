#ifndef TOSHI_TNODELIST_H
#define TOSHI_TNODELIST_H

#include "toshi/Defines.h"

// Toshi's intrusive doubly linked list (as in OpenBarnyard). T derives from
// TNodeList<T>::TNode. The list's root is a node too, so an empty list's root
// points at itself. TNode has an empty destructor: TMemory's destructor runs
// an empty loop over its array of nodes, which only a declared destructor gives.
template <class T>
class TNodeList {
public:
    class TNode {
    public:
        TNode()
        {
            m_pNext = static_cast<T *>(this);
            m_pPrev = static_cast<T *>(this);
            m_pList = TNULL;
        }
        ~TNode() {}

        T *Next() const { return m_pNext; }
        T *Prev() const { return m_pPrev; }
        void Remove() { m_pList->Remove(static_cast<T *>(this)); }
        void SetList(TNodeList *a_pList) { m_pList = a_pList; }
        TNodeList *GetList() const { return m_pList; }

        TNodeList *m_pList; // 0x0
        T *m_pNext;         // 0x4
        T *m_pPrev;         // 0x8
    };

    TNodeList() { m_iCount = 0; }
    ~TNodeList() { DeleteAll(); }

    void InsertAfter(T *a_pInsertAfter, T *a_pNode)
    {
        a_pNode->SetList(this);
        a_pNode->m_pNext = a_pInsertAfter->m_pNext;
        a_pNode->m_pPrev = a_pInsertAfter;
        a_pNode->m_pNext->m_pPrev = a_pNode;
        a_pInsertAfter->m_pNext = a_pNode;
        m_iCount++;
    }

    void InsertBefore(T *a_pInsertBefore, T *a_pNode)
    {
        a_pNode->SetList(this);
        a_pNode->m_pNext = a_pInsertBefore;
        a_pNode->m_pPrev = a_pInsertBefore->m_pPrev;
        a_pNode->m_pPrev->m_pNext = a_pNode;
        a_pInsertBefore->m_pPrev = a_pNode;
        m_iCount++;
    }

    T *Remove(T *a_pNode)
    {
        a_pNode->SetList(TNULL);
        a_pNode->m_pPrev->m_pNext = a_pNode->m_pNext;
        a_pNode->m_pNext->m_pPrev = a_pNode->m_pPrev;
        a_pNode->m_pNext = a_pNode;
        a_pNode->m_pPrev = a_pNode;
        m_iCount--;
        return a_pNode;
    }

    void RemoveAll()
    {
        while (!IsEmpty())
            Remove(Head());
    }

    T *RemoveHead()
    {
        if (!IsEmpty())
            return Remove(Head());
        return TNULL;
    }

    void Delete(T *a_pNode)
    {
        Remove(a_pNode);
        delete a_pNode;
    }

    void DeleteHead() { Delete(Head()); }

    void DeleteAll()
    {
        while (!IsEmpty())
            DeleteHead();
    }

    void InsertHead(T *a_pNode) { InsertAfter(End(), a_pNode); }
    void InsertTail(T *a_pNode) { InsertBefore(End(), a_pNode); }

    TBOOL IsEmpty() const { return Begin() == End(); }
    TINT Count() const { return m_iCount; }
    T *Head() const { return m_oRoot.m_pNext; }
    T *Tail() const { return m_oRoot.m_pPrev; }
    T *Begin() const { return m_oRoot.m_pNext; }
    T *End() const { return static_cast<T *>(&m_oRoot); }

    mutable TNode m_oRoot; // 0x0
    TINT m_iCount;         // 0xC
};

#endif
