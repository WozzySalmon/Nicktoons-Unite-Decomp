// Unit 0x7F062634-0x7F062D44: the block stacks.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "game/ACollisionHitPool.h"

// --- The pool of 0x50-byte blocks and its owners.

typedef TStack<ACollisionHitBlock *, 0x80> BlockStack;

typedef TStack<ACollisionHitBlockOwner *, 5> OwnerStack;

TUnk7F062634Pool g_oCollisionHitPool(-1);

// Defined at the end, in the original's order.
template<> void TUnk7F062634Pool::Push(ACollisionHitBlock *const &a_rItem);
template<> TBOOL TUnk7F062634Pool::IsEmpty() const;
template<> ACollisionHitBlock *&TUnk7F062634Pool::Top();
template<> ACollisionHitBlock *&TUnk7F062634Pool::Pop();
template<> TBOOL BlockStack::IsFull() const;
template<> void BlockStack::Push(ACollisionHitBlock *const &a_rItem);
template<> ACollisionHitBlock *&BlockStack::Pop();
template<> TBOOL BlockStack::IsEmpty() const;
template<> ACollisionHitBlock *&BlockStack::Top();
template<> void OwnerStack::Push(ACollisionHitBlockOwner *const &a_rItem);
template<> TBOOL OwnerStack::IsEmpty() const;
template<> ACollisionHitBlockOwner *&OwnerStack::Top();
template<> ACollisionHitBlockOwner *&OwnerStack::Pop();
template<> TBOOL OwnerStack::IsFull() const;

void CreateHitBlocks()
{
    for (TINT i = 0; i < 0x400; i++) {
        TINT *piBlock = static_cast<TINT *>(TMalloc(0x50, TNULL, TNULL, -1));
        *piBlock = 2;
        ACollisionHitBlock *pBlock = reinterpret_cast<ACollisionHitBlock *>(piBlock);
        g_oCollisionHitPool.Push(pBlock);
    }
}

struct ACollisionMaskName {
    const TCHAR *m_szName; // 0x0
    TINT m_iValue;         // 0x4
};

extern const ACollisionMaskName g_aCollisionMaskNames[] __asm__("g_aCollisionMaskNames");
const ACollisionMaskName g_aCollisionMaskNames[] = {
    { "CollisionMask_Allies", 0x1 },
    { "CollisionMask_Enemies", 0x2 },
    { "CollisionMask_Phased", 0x10 },
    { "CollisionMask_Shield", 0x20 },
    { "CollisionMask_Players", 0x100 },
};

void DestroyHitBlocks()
{
    while (!g_oCollisionHitPool.IsEmpty()) {
        TFree(g_oCollisionHitPool.Top());
        g_oCollisionHitPool.Pop();
    }
}

TINT GetCollisionMask(const TCHAR *a_szName)
{
    for (TINT i = 0; i <= 4; i++) {
        if (TStringManager::String8CompareNoCase(a_szName, g_aCollisionMaskNames[i].m_szName, -1) == 0)
            return g_aCollisionMaskNames[i].m_iValue;
    }
    return 0;
}

ACollisionHitBlockOwner::ACollisionHitBlockOwner(TINT a_iUnk00)
{
    m_iUnk00 = a_iUnk00;
    m_oFree.m_iTop = -1;
}

ACollisionHitBlockOwner::~ACollisionHitBlockOwner()
{
    ReturnAllBlocks();
}

ACollisionHitBlock *ACollisionHitBlockOwner::NewBlock(TINT a_iValue)
{
    if (g_oCollisionHitPool.IsEmpty() || m_oFree.IsFull())
        return TNULL;
    ACollisionHitBlock *pBlock = TNULL;
    pBlock = g_oCollisionHitPool.Top();
    g_oCollisionHitPool.Pop();
    pBlock->m_iUnk00 = a_iValue;
    m_oFree.Push(pBlock);
    return pBlock;
}

void ACollisionHitBlockOwner::ReturnBlocks()
{
    while (!m_oFree.IsEmpty()) {
        g_oCollisionHitPool.Push(m_oFree.Top());
        m_oFree.Pop();
    }
}

void ACollisionHitBlockOwner::ReturnAllBlocks()
{
    while (!m_oFree.IsEmpty()) {
        g_oCollisionHitPool.Push(m_oFree.Top());
        m_oFree.Pop();
    }
}

ACollisionHitPool::ACollisionHitPool()
    : m_oFree(-1), m_oInUse(-1)
{
    for (TINT i = 0; i < 5; i++) {
        ACollisionHitBlockOwner *pOwner = new ACollisionHitBlockOwner(0);
        m_oFree.Push(pOwner);
    }
}

ACollisionHitPool::~ACollisionHitPool()
{
    Clear();
    while (!m_oFree.IsEmpty()) {
        delete m_oFree.Top();
        m_oFree.Pop();
    }
}

ACollisionHitBlockOwner *ACollisionHitPool::NewOwner(TINT a_iUnk)
{
    if (m_oFree.IsEmpty() || m_oInUse.IsFull())
        return TNULL;
    ACollisionHitBlockOwner *pOwner = TNULL;
    pOwner = m_oFree.Top();
    m_oFree.Pop();
    pOwner->m_iUnk00 = a_iUnk;
    m_oInUse.Push(pOwner);
    return pOwner;
}

void ACollisionHitPool::ReturnOwner(ACollisionHitBlockOwner *a_pOwner)
{
    m_oInUse.Pop();
    a_pOwner->ReturnBlocks();
    m_oFree.Push(a_pOwner);
}

void ACollisionHitPool::ReturnOwners()
{
    while (!m_oInUse.IsEmpty()) {
        ACollisionHitBlockOwner *pOwner = m_oInUse.Top();
        m_oInUse.Pop();
        pOwner->ReturnBlocks();
        m_oFree.Push(pOwner);
    }
}

void ACollisionHitPool::Clear()
{
    while (!m_oInUse.IsEmpty()) {
        ACollisionHitBlockOwner *pOwner = m_oInUse.Top();
        m_oInUse.Pop();
        pOwner->ReturnBlocks();
        pOwner->ReturnAllBlocks();
        m_oFree.Push(pOwner);
    }
}

// The instances, in the original's order.
template<> void TUnk7F062634Pool::Push(ACollisionHitBlock *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 0x3FF)
        m_aItems[m_iTop] = a_rItem;
}

template<> TBOOL TUnk7F062634Pool::IsEmpty() const
{
    return m_iTop < 0;
}

template<> ACollisionHitBlock *&TUnk7F062634Pool::Top()
{
    return m_aItems[m_iTop];
}

template<> ACollisionHitBlock *&TUnk7F062634Pool::Pop()
{
    return m_aItems[m_iTop--];
}

template<> TBOOL BlockStack::IsFull() const
{
    return m_iTop >= 0x7F;
}

template<> void BlockStack::Push(ACollisionHitBlock *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 0x7F)
        m_aItems[m_iTop] = a_rItem;
}

template<> ACollisionHitBlock *&BlockStack::Pop()
{
    return m_aItems[m_iTop--];
}

template<> TBOOL BlockStack::IsEmpty() const
{
    return m_iTop < 0;
}

template<> ACollisionHitBlock *&BlockStack::Top()
{
    return m_aItems[m_iTop];
}

template<> void OwnerStack::Push(ACollisionHitBlockOwner *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 4)
        m_aItems[m_iTop] = a_rItem;
}

template<> TBOOL OwnerStack::IsEmpty() const
{
    return m_iTop < 0;
}

template<> ACollisionHitBlockOwner *&OwnerStack::Top()
{
    return m_aItems[m_iTop];
}

template<> ACollisionHitBlockOwner *&OwnerStack::Pop()
{
    return m_aItems[m_iTop--];
}

template<> TBOOL OwnerStack::IsFull() const
{
    return m_iTop >= 4;
}
