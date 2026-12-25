#ifndef GAME_APLAYERCOLLISIONMASKVIEW_H
#define GAME_APLAYERCOLLISIONMASKVIEW_H

#include "toshi/Defines.h"

// The object at a player's 0x554, whose only function AWeaponPhaseShift
// calls. Its own unit is still the original's code, so the function keeps
// its address's name.
class APlayerCollisionMaskView {
public:
    void SetCollisionMask(TINT a_iUnk) __asm__("SetCollisionMask__16AWeaponGhostFisti");
};

#endif
