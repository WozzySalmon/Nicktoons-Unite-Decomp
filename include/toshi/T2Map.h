#ifndef TOSHI_T2MAP_H
#define TOSHI_T2MAP_H

#include "toshi/T2RedBlackTree.h"

// Toshi's key/value pair, ordered by its key with C.
template <class K, class V, class C>
class T2Pair {
public:
    // One constructor with a default value: a separate key-only constructor
    // (m_Second(V())) builds the pair through a pointer register in
    // TPString8Pool::Remove and TPString8::Create. Both members are
    // copy-constructed: the tree's Insert (fn_7F0534E4) calls TString8's copy
    // constructor for the key, and ASSeqController's map copy-constructs its
    // value's two strings (assigning them would default-construct them first).
    T2Pair(const K &a_rFirst, const V &a_rSecond = V()) : m_First(a_rFirst), m_Second(a_rSecond) {}
    T2Pair(const T2Pair &a_rOther) : m_First(a_rOther.m_First), m_Second(a_rOther.m_Second) {}

    // By value, as in OpenBarnyard (AInputMapManager::GetCommandCode copies
    // the value before comparing its name).
    V GetSecond() const { return m_Second; }

    static TINT Compare(const T2Pair &a, const T2Pair &b) { return C::Compare(a.m_First, b.m_First); }

    K m_First;  // 0x0
    V m_Second; // 0x4
};

// Toshi's map (names as in OpenBarnyard). Here it derives from its tree.
template <class K, class V, class C>
class T2Map : public T2RedBlackTree<T2Pair<K, V, C>, T2Pair<K, V, C> > {
public:
    typedef T2Pair<K, V, C> Pair;
    typedef T2RedBlackTree<Pair, Pair> Tree;
    typedef typename Tree::Iterator Iterator;
    typedef typename Tree::Node Node;

    T2Map(T2Allocator *a_pAllocator);
    ~T2Map();

    TBOOL IsEmpty() const;
    TINT Size() const;
    // Through the map's own (out-of-line) Begin and End.
    void Clear();
    Iterator Begin();
    Iterator End();
    void Remove(Iterator a_oIterator);
    Iterator Insert(const K &a_rKey, const V &a_rValue);
    // Compares the key itself: no pair is built (AInputMapManager).
    Iterator Find(const K &a_rKey)
    {
        Node *pNode = static_cast<Node *>(this->m_oRoot.m_pLeft);
        while (pNode != &this->ms_oNil) {
            TINT iCmp = C::Compare(pNode->m_Value.m_First, a_rKey);
            if (iCmp == 0) {
                Iterator it(pNode);
                return it;
            }
            pNode = static_cast<Node *>(iCmp > 0 ? pNode->m_pLeft : pNode->m_pRight);
        }
        return static_cast<Node *>(&this->m_oRoot);
    }
    Iterator FindLast(const K &a_rKey) { return Tree::FindLast(Pair(a_rKey)); }
    TBOOL IsValid(const Iterator &a_rIt) { return a_rIt != End(); }
};

template <class K, class V, class C>
T2Map<K, V, C>::T2Map(T2Allocator *a_pAllocator) : Tree(a_pAllocator)
{
}

template <class K, class V, class C>
T2Map<K, V, C>::~T2Map()
{
}

template <class K, class V, class C>
TBOOL T2Map<K, V, C>::IsEmpty() const
{
    return m_iNumElements == 0;
}

template <class K, class V, class C>
TINT T2Map<K, V, C>::Size() const
{
    return this->m_iNumElements;
}

template <class K, class V, class C>
void T2Map<K, V, C>::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    this->DeleteNodes(&it, &end);
}

template <class K, class V, class C>
typename T2Map<K, V, C>::Iterator T2Map<K, V, C>::Begin()
{
    return Tree::Begin();
}

template <class K, class V, class C>
typename T2Map<K, V, C>::Iterator T2Map<K, V, C>::End()
{
    return Tree::End();
}

template <class K, class V, class C>
void T2Map<K, V, C>::Remove(Iterator a_oIterator)
{
    Tree::Delete(a_oIterator.GetNode());
}

template <class K, class V, class C>
typename T2Map<K, V, C>::Iterator T2Map<K, V, C>::Insert(const K &a_rKey, const V &a_rValue)
{
    return Tree::Insert(Pair(a_rKey, a_rValue));
}

#endif
