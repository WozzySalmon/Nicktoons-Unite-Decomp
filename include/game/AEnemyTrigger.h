#ifndef GAME_AENEMYTRIGGER_H
#define GAME_AENEMYTRIGGER_H

#include "game/ANTWorldEntity.h"
#include "game/TUnk7F13ED24.h"

// The enemy trigger has the same later TUnk7F13ED24 base at 0xD0 as the
// other triggers. Its own unit is still the original code.
class AEnemyTrigger : public ANTWorldEntity, public TUnk7F13ED24 {
public:
    static TClass ms_oClass;
};

#endif
