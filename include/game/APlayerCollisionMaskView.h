#ifndef GAME_APLAYERCOLLISIONMASKVIEW_H
#define GAME_APLAYERCOLLISIONMASKVIEW_H

#include "toshi/Defines.h"

// The object at a player's 0x554, whose only function AWeaponPhaseShift calls.
class APlayerCollisionMaskView {
public:
    void SetCollisionMask(TINT a_iUnk) __asm__("SetCollisionMask__16AWeaponGhostFisti");
};

#endif
