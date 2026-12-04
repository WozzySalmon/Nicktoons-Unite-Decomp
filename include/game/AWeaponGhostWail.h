#ifndef GAME_AWEAPONGHOSTWAIL_H
#define GAME_AWEAPONGHOSTWAIL_H

#include "game/AWeapon.h"

// Danny Phantom's ghostly wail (0x28 bytes, ADanny+0x55C). Its class is
// registered with TObject as TClass's parent, like AWeaponGhostFist, but
// it is an AWeapon. While it is active, each of its two timers fires an
// AProjectileGhostWail from the holder's head bone when it passes its
// interval (the intervals and the starting values are in
// TUnk8019599CInner). The code is in src/game/AWeaponGhostWail.cpp.
class AWeaponGhostWail : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponGhostWail();
    virtual ~AWeaponGhostWail();

    virtual TINT Unk7F18BA04() { return 3; }
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime);
    virtual void Unk7F18BA14(void *a_pEntity);
    virtual TBOOL Unk7F18B4BC() { return TFALSE; }

    // Starts the wail (if it isn't active): the timers start at minus the
    // starting values.
    void Unk7F19431C();
    void Unk7F194364();
    // Stops the wail if it is active, and clears the state and m_fUnk24.
    void Unk7F194370();
    void Unk7F1947B4(TINT a_iUnk);

    TBOOL m_bActive;      // 0x10
    TINT m_iHeadBone;     // 0x14: the holder's "c_head" bone
    TFLOAT m_afTimers[2]; // 0x18
    TINT m_iUnk20;        // 0x20: the state ADanny reads
    TFLOAT m_fUnk24;      // 0x24: time towards the next drain of the holder's power
};

#endif
