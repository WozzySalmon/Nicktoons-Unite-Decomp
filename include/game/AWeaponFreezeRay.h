#ifndef GAME_AWEAPONFREEZERAY_H
#define GAME_AWEAPONFREEZERAY_H

#include "game/ATimmyWeapon.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

class TMatrix44;
class TPString8;

// Timmy's freeze ray (0x28 bytes). The two counted model instances are the
// snowflake and glow effects, "nozzle" is a joint of the first one and its
// index is cached at 0x1C. The code is in src/game/AWeaponFreezeRay.cpp.
// Only the functions that differ from ATimmyWeapon are declared here; the
// other virtual functions keep their parents' declarations and addresses.
class AWeaponFreezeRay : public ATimmyWeapon {
    TDECLARE_CLASS();

public:
    AWeaponFreezeRay();
    virtual ~AWeaponFreezeRay();

    virtual TINT Unk7F18BA04(); // inline: returns 0xF (a weapon type)
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime);
    virtual void Unk7F18BA10(const TVector4 &a_rVec, TBOOL a_bUnk);
    virtual TBOOL Unk7F18B470(); // inline: the flag at 0x18
    virtual void Unk7F18B490(TBOOL a_bUnk);
    virtual void Unk64(void *a_pUnk);
    virtual void *Unk6C(); // inline: the word at 0x18
    virtual void Unk70();
    virtual TVector4 Unk74();

    // Non-virtual: scales the three model velocities for a charge.
    void Unk7F19285C(TFLOAT a_fValue);

    TRef<AModelInstance> m_oUnk10; // 0x10: the "fx_snowflake" model
    TRef<AModelInstance> m_oUnk14; // 0x14: the "fx_glowwhite" model
    AAnimatableObject *m_pUnk18;     // 0x18: the powerup data
    TINT m_iUnk1C;                   // 0x1C: the "nozzle" joint
    AParticleSystemGeneric *m_pEffect20;    // 0x20: the active particle effect
    TINT m_iUnk24;                   // 0x24: 0 or 1
};

// A callback registered on the snowflake model (its code is in another unit).

#endif
