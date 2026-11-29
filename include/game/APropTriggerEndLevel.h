#ifndef GAME_APROPTRIGGERENDLEVEL_H
#define GAME_APROPTRIGGERENDLEVEL_H

#include "game/APropTrigger.h"
#include "game/TUnk80195958.h"

// APropTrigger that ends the level: slot 32 checks the trigger's slot-72
// test against the players and sets the end-of-level flag when it succeeds;
// slot 43 sets the same flag. It has no data of its own.
class APropTriggerEndLevel : public APropTrigger {
    TDECLARE_CLASS();

public:
    virtual ~APropTriggerEndLevel() {}

    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
};

#endif
