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
        TBOOL IsLinked() const { return m_pList != TNULL; }

        TNodeList *m_pList; // 0x0
        T *m_pNext;         // 0x4
        T *m_pPrev;         // 0x8
    };

    // As in OpenBarnyard: no comparison operators, iterators compare as
    // pointers through operator T *. A loop test against End() builds and
    // destroys a temporary each time (TKernelInterface::FindInterface); one
    // against a named end iterator is a plain compare of two loads
    // (TInputInterface's loops).
    class Iterator {
    public:
        Iterator() : m_pPtr(TNULL) {}
        Iterator(T *a_pPtr) : m_pPtr(a_pPtr) {}
        ~Iterator() {}

        // OpenBarnyard's and OpenJPOG's accessors, which the operators use.
        // Their inline notes count toward haifa-sched's 100-insn region
        // limit: TTextureFactory::Dump's loop is only over it (no
        // interblock motion, as in the original) with them.
        T *Get() const { return m_pPtr; }
        TBOOL IsNull() const { return m_pPtr == TNULL; }
        T *operator->() const { return Get(); }
        operator T *() const { return Get(); }
        // OpenBarnyard's TNodeList::Iterator has these; the particle-list
        // loops compare iterators with == (game/AShieldVlad.cpp).
        TBOOL operator==(const Iterator &a_rOther) const { return m_pPtr == a_rOther.m_pPtr; }
        // Checks for TNULL (FindInterface's loop does).
        void operator++(TINT)
        {
            if (!IsNull())
                m_pPtr = m_pPtr->Next();
        }
        // The prefix form tests the pointer itself: with IsNull,
        // TGUITextureAnimationBlock::Save's loop has two more insns at GCSE
        // and its spill slots come out in another order.
        Iterator &operator++()
        {
            if (m_pPtr)
                m_pPtr = m_pPtr->Next();
            return *this;
        }
        void operator--(TINT)
        {
            if (m_pPtr)
                m_pPtr = m_pPtr->Prev();
        }

        T *m_pPtr;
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

    // Toshi 1.0 form (OpenJPOG's TNodeList): the root node is passed by
    // reference, so the insert-before address is the list's own address.
    void InsertBefore(TNode &a_rInsertBefore, TNode &a_rNode)
    {
        T *pInsertBefore = static_cast<T *>(&a_rInsertBefore);
        T *pNode = static_cast<T *>(&a_rNode);
        pNode->SetList(this);
        pNode->m_pNext = pInsertBefore;
        pNode->m_pPrev = pInsertBefore->m_pPrev;
        pNode->m_pPrev->m_pNext = pNode;
        pInsertBefore->m_pPrev = pNode;
        m_iCount++;
    }

    // m_pNext is reset through the node itself (TNode &), m_pPrev through T:
    // with the node not at the start of T, the original's store of m_pNext
    // uses the node's address (TInputInterface::ReleaseAllDevices).
    T *Remove(T *a_pNode)
    {
        TNode &rNode = *a_pNode;
        a_pNode->SetList(TNULL);
        a_pNode->m_pPrev->m_pNext = a_pNode->m_pNext;
        a_pNode->m_pNext->m_pPrev = a_pNode->m_pPrev;
        rNode.m_pNext = a_pNode;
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

    // OpenBarnyard's.
    T *RemoveTail()
    {
        if (!IsEmpty())
            return Remove(Tail());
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

    // Moves every node of a_rList to the end of this list (OpenBarnyard's;
    // the three nodes are read before the empty test, AParticleManager::Update).
    void InsertListTail(TNodeList &a_rList)
    {
        T *pFirst = a_rList.m_oRoot.m_pNext;
        T *pTail = m_oRoot.m_pPrev;
        T *pLast = a_rList.m_oRoot.m_pPrev;
        if (a_rList.IsEmpty())
            return;
        for (Iterator it = pFirst; it != a_rList.End(); it++)
            it->SetList(this);
        m_iCount += a_rList.m_iCount;
        pTail->m_pNext = pFirst;
        pFirst->m_pPrev = pTail;
        pLast->m_pNext = static_cast<T *>(&m_oRoot);
        m_oRoot.m_pPrev = pLast;
        a_rList.m_iCount = 0;
        a_rList.m_oRoot.m_pPrev = static_cast<T *>(&a_rList.m_oRoot);
        a_rList.m_oRoot.m_pNext = static_cast<T *>(&a_rList.m_oRoot);
    }

    void InsertHead(T *a_pNode) { InsertAfter(End(), a_pNode); }
    void InsertTail(T *a_pNode) { InsertBefore(End(), a_pNode); }
    void InsertTail(T &a_rNode) { InsertBefore(m_oRoot, a_rNode); }

    // Compares as nodes: with the node not at the start of T, GCC checks the
    // T pointer for TNULL before converting it (TKernelInterface's destructor).
    TBOOL IsEmpty() const { return m_oRoot.m_pNext == &m_oRoot; }
    TINT Count() const { return m_iCount; }
    T *Head() const { return m_oRoot.m_pNext; }
    T *Tail() const { return m_oRoot.m_pPrev; }
    Iterator Begin() const { return m_oRoot.m_pNext; }
    Iterator End() const { return static_cast<T *>(&m_oRoot); }

    mutable TNode m_oRoot; // 0x0
    TINT m_iCount;         // 0xC
};

#endif
