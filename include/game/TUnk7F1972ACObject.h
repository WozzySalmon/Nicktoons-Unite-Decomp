#ifndef GAME_TUNK7F1972ACOBJECT_H
#define GAME_TUNK7F1972ACOBJECT_H

#include "toshi/Defines.h"

// The object at a player's 0x554, whose only function AWeaponPhaseShift
// calls. Its own unit is still the original's code, so the function keeps
// its address's name.
class TUnk7F1972ACObject {
public:
    void SetCollisionMask(TINT a_iUnk) __asm__("SetCollisionMask__16AWeaponGhostFisti");
};

#endif
