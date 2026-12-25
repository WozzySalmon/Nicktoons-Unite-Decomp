#ifndef GAME_AESCORTWAYPOINTVIEW_H
#define GAME_AESCORTWAYPOINTVIEW_H

#include "game/ANTWorldEntity.h"

// The selected entity at 0xC8: its translation is at 0x60 (ANTWorldEntity)
// and the next link of the escort chain is at 0xD8 (AAIBehaviour::AdvancePathNode), the
// previous one at 0xDC (ASandyBehaviourEscort's AAIBehaviour::SelectSchedule).
class AEscortWaypointView : public ANTWorldEntity {
public:
    TUINT8 m_aUnkD0[0x8];   // 0xD0
    AEscortWaypointView *m_pNextWaypoint; // 0xD8
    AEscortWaypointView *m_pTriggerTarget; // 0xDC
};

#endif
