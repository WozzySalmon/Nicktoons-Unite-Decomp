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

    virtual TINT GetWeaponType(); // inline: returns 0xF (a weapon type)
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Fire(const TVector4 &a_rVec, TBOOL a_bCharged);
    virtual TBOOL IsVisible(); // inline: the flag at 0x18
    virtual void SetVisible(TBOOL a_bVisible);
    virtual void AttachTo(ANTWorldEntity *a_pEntity);
    virtual void *GetWeaponModel(); // inline: the word at 0x18
    virtual void UpdateAttachments();
    virtual TVector4 GetMuzzlePosition();

    // Non-virtual: scales the three model velocities for a charge.
    void SetChargeScale(TFLOAT a_fValue);

    TRef<AModelInstance> m_pSnowflake; // 0x10: the "fx_snowflake" model
    TRef<AModelInstance> m_pGlowModel; // 0x14: the "fx_glowwhite" model
    AAnimatableObject *m_pAnimatable; // 0x18: the gun
    TINT m_iNozzleBone;                   // 0x1C: the "nozzle" joint
    AParticleSystemGeneric *m_pEffect;    // 0x20: the active particle effect
    TINT m_iVisible;                   // 0x24: 0 or 1
};

// A callback registered on the snowflake model (its code is in another unit).

#endif
