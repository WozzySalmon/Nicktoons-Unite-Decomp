#ifndef GAME_AWAYPOINTENTITY_H
#define GAME_AWAYPOINTENTITY_H

#include "game/ANTWorldEntity.h"

// A world entity that links to other entities by their pooled names: slot 34
// reads the "Loop", "NextWaypoint" and "TriggerTarget" properties and slot 35
// turns the trailing number of the entity's own name into the name of the next
// waypoint. 0xE0 bytes, alignment 16; its code is in
// src/game/AWaypointEntity.cpp.
class AWaypointEntity : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    AWaypointEntity();
    virtual ~AWaypointEntity();

    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35

    AWaypointEntity *m_pNextInPath; // 0xD0
    TINT m_iLoop;            // 0xD4
    // The name read from the property, then the entity with that name.
    union {
        const TCHAR *m_szNextWaypoint;
        ANTWorldEntity *m_pNextWaypoint;
    }; // 0xD8
    union {
        const TCHAR *m_szTriggerTarget;
        ANTWorldEntity *m_pTriggerTarget;
    }; // 0xDC
};

#endif
