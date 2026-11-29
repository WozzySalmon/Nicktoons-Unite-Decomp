#ifndef GAME_AWEAPONGHOSTPHASEABLE_H
#define GAME_AWEAPONGHOSTPHASEABLE_H

#include "game/AWeapon.h"
#include "toshi/TPString8.h"

// A ghost enemy's weapon (0x1C bytes), the base of AWeaponGhostBaton,
// AWeaponGhostCutlass and AWeaponGhostMace. Only declared as far as they
// need: its unit (game/Unk7F193E84.cpp) is still the original's code. The
// constructor takes the name of the weapon's model (each subclass passes
// a TPString8Static of its own).
class AWeaponGhostPhaseable : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponGhostPhaseable(const TPString8 &a_rModelName);
    virtual ~AWeaponGhostPhaseable();

    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime) __asm__("fn_7F1940D0"); // does nothing
    void Unk7F1940D4(TBOOL a_bUnk) __asm__("fn_7F1940D4");

    TBOOL m_bUnk10; // 0x10
    TINT m_iUnk14;  // 0x14: 0x41 at first
    void *m_pUnk18; // 0x18: an 8-byte object
};

#endif
