#ifndef GAME_AWEAPONGHOSTMACE_H
#define GAME_AWEAPONGHOSTMACE_H

#include "game/AWeaponGhostPhaseable.h"

// AWeaponGhostPhaseable with the model "GhostGen_Mace" (0x1C bytes, no data of its
// own). Its destructor is implicit. The code is in src/game/AWeaponGhostMace.cpp.
class AWeaponGhostMace : public AWeaponGhostPhaseable {
    TDECLARE_CLASS();

public:
    AWeaponGhostMace();
};

#endif
