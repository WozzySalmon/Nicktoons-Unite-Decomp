#ifndef GAME_AWEAPONGHOSTBATON_H
#define GAME_AWEAPONGHOSTBATON_H

#include "game/AWeaponGhostPhaseable.h"

// AWeaponGhostPhaseable with the model "GhostGrd_Baton" (0x1C bytes, no data of its
// own). Its destructor is implicit. The code is in src/game/AWeaponGhostBaton.cpp.
class AWeaponGhostBaton : public AWeaponGhostPhaseable {
    TDECLARE_CLASS();

public:
    AWeaponGhostBaton();
};

#endif
