#ifndef GAME_AWEAPONGHOSTWAIL_H
#define GAME_AWEAPONGHOSTWAIL_H

#include "game/AWeapon.h"

// Danny Phantom's ghostly wail (0x28 bytes, ADanny+0x55C). Its class is
// registered with TObject as TClass's parent, like AWeaponGhostFist, but
// it is an AWeapon. While it is active, each of its two timers fires an
// AProjectileGhostWail from the holder's head bone when it passes its
// interval (the intervals and the starting values are in
// AEffectTuning). The code is in src/game/AWeaponGhostWail.cpp.
class AWeaponGhostWail : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponGhostWail();
    virtual ~AWeaponGhostWail();

    virtual TINT GetWeaponType() { return 3; }
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void SetOwner(ANTWorldEntity *a_pEntity);
    virtual TBOOL IsUnlocked() { return TFALSE; }

    // Starts the wail (if it isn't active): the timers start at minus the
    // starting values.
    void StartWail();
    void EndWail();
    // Stops the wail if it is active, and clears the state and m_fDrainTime.
    void CancelWail();
    void SetWailState(TINT a_iWailState);

    TBOOL m_bActive;      // 0x10
    TINT m_iHeadBone;     // 0x14: the holder's "c_head" bone
    TFLOAT m_afTimers[2]; // 0x18
    TINT m_iWailState;        // 0x20: the state ADanny reads
    TFLOAT m_fDrainTime;      // 0x24: time towards the next drain of the holder's power
};

#endif
