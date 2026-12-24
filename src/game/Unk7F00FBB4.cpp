// Template copies of list and array functions that other units call, after
// the main menu's screens and before AGameLoader: T2DList's PushBack, IsEmpty
// and PopFront, the waypoint free list's DeleteAll, the AI behaviours'
// player list IsEmpty, the collision hit array's Size and Push, and the
// collision set's Size.
#include "toshi/T2DList.h"
#include "game/AAIWaypoint.h"
#include "game/AAIEnemyNode.h"
#include "game/ACollisionManager2.h"
#include "game/ACameraCollisionEdge.h"

void T2GenericDList::PushBack(Node *a_pNode)
{
    a_pNode->InsertBefore(&m_oRoot);
}

TBOOL T2GenericDList::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

T2GenericDList::Node *T2GenericDList::PopFront()
{
    Node *pNode = m_oRoot.m_pNext;
    pNode->Remove();
    return pNode;
}

void AAIWaypointFreeList::DeleteAll()
{
    while (!IsEmpty())
        delete static_cast<AAIWaypoint *>(PopFront());
}

bool TUnk7F0AEBDCNodeList::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

TINT ACollisionHitList::Size()
{
    return m_iCount;
}

ACollisionHitRecord *ACollisionHitList::PushBack()
{
    return &m_aHits[m_iCount++];
}

TINT ACollisionModelSet::Size()
{
    return m_iCount;
}
