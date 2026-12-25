#ifndef GAME_AWEAPONGHOSTPHASEABLE_H
#define GAME_AWEAPONGHOSTPHASEABLE_H

#include "game/AWeapon.h"
#include "toshi/TPString8.h"

// A ghost enemy's weapon (0x1C bytes), the base of AWeaponGhostBaton,
// AWeaponGhostCutlass and AWeaponGhostMace. Only declared as far as they need:
// its unit is game/AWeaponGhostPhaseable.cpp. The constructor takes the name of the
// weapon's model (each subclass passes a TPString8Static of its own).
class AWeaponGhostPhaseable : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponGhostPhaseable(const TPString8 &a_rModelName);
    virtual ~AWeaponGhostPhaseable();

    virtual void Update(TFLOAT a_fDeltaTime); // does nothing
    void SetGhostly(TBOOL a_bGhostly);

    TBOOL m_bGhostly; // 0x10
    TINT m_iCollisionMask;  // 0x14: 0x41 at first
    class APhaseFunctor *m_pRayCallback; // 0x18: hits what is in the weapon's own phase
};

#endif
