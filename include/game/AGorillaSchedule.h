#ifndef GAME_AGORILLASCHEDULE_H
#define GAME_AGORILLASCHEDULE_H

#include "game/AAISchedule.h"

// AGorillaSchedule (0x40 bytes, aligned to 4) is built in
// game/Unk7F1A9868.cpp; only its TClass is needed here. Its vtable is
// _vt.16AGorillaSchedule.
class AGorillaSchedule : public AAISchedule {
    TDECLARE_CLASS();
};

#endif
