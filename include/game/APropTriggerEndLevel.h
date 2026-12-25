#ifndef GAME_APROPTRIGGERENDLEVEL_H
#define GAME_APROPTRIGGERENDLEVEL_H

#include "game/APropTrigger.h"
#include "game/ANickToonsWorldState.h"

// APropTrigger that ends the level: slot 32 checks the trigger's slot-72
// test against the players and sets the end-of-level flag when it succeeds;
// slot 43 sets the same flag. It has no data of its own.
class TPString8;
class APropTriggerEndLevel : public APropTrigger {
    TDECLARE_CLASS();

public:
    virtual ~APropTriggerEndLevel() {}

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
};

#endif
