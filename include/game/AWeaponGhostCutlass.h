#ifndef GAME_AWEAPONGHOSTCUTLASS_H
#define GAME_AWEAPONGHOSTCUTLASS_H

#include "game/AWeaponGhostPhaseable.h"

// AWeaponGhostPhaseable with the model "ghostpirate_cutlass" (0x1C bytes, no data of its
// own). Its destructor is implicit. The code is in src/game/AWeaponGhostCutlass.cpp.
class AWeaponGhostCutlass : public AWeaponGhostPhaseable {
    TDECLARE_CLASS();

public:
    AWeaponGhostCutlass();
};

#endif
