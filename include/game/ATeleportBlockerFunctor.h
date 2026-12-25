#ifndef GAME_ATELEPORTBLOCKERFUNCTOR_H
#define GAME_ATELEPORTBLOCKERFUNCTOR_H

#include "game/ANTWorldEntity.h"
#include "game/ATeleportBlocker.h"
#include "game/ACollisionFunctor.h"

// The collision filter APlayerBehaviour passes to the world's box and ray
// searches (vtable _vt.23ATeleportBlockerFunctor: ACollisionFunctor's slots with slot 5
// overridden). Slot 5 is told each collision object hit and stops the search
// at a teleport blocker that blocks this kind of search (flags at 0x8/0xC);
// m_bBlocked then reads TTRUE. Its slot 5 is emitted after the unit's static
// initialiser.
class ATeleportBlockerFunctor : public ACollisionFunctor {
public:
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit);

    TBOOL m_bBlocked; // 0x4: set when a blocker was hit
    TINT m_iAllowsIntoArea;  // 0x8
    TINT m_iAllowsOutOfArea;  // 0xC
};

#endif
