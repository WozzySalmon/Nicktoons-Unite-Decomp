// Unit 0x7F1B721C-0x7F1B73E4: AAIWaypoint and its global free list
// (include/game/AAIWaypoint.h).
#include <new>
#include "game/AAIWaypoint.h"
#include "toshi/TMemory.h"

AAIWaypoint::AAIWaypoint()
    : m_vPosition(TVector4::VEC_ZERO)
{
    m_fRadius = 0.0f;
    m_pNode = TNULL;
    AAIWaypointClearFlags(m_auiFlags);
}

AAIWaypoint::~AAIWaypoint()
{
}

AAIWaypoint *AAIWaypoint::GetFreeWaypoint()
{
    if (sm_FreeList.IsEmpty()) {
        for (TINT i = 0x40; i != 0; i--)
            sm_FreeList.PushBack(new AAIWaypoint);
    }
    return (AAIWaypoint *)sm_FreeList.PopBack();
}

AAIWaypointFreeList AAIWaypoint::sm_FreeList;

T2GenericDList::Node *T2GenericDList::PopBack()
{
    Node *pNode = m_oRoot.m_pPrev;
    pNode->Remove();
    return pNode;
}
