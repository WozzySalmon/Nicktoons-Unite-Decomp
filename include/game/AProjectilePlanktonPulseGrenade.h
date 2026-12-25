#ifndef GAME_APROJECTILEPLANKTONPULSEGRENADE_H
#define GAME_APROJECTILEPLANKTONPULSEGRENADE_H

#include "game/AProjectile.h"
#include "game/AProjectileShadow.h"
#include "game/AWeaponWaterSprayImpl.h"

class ANamedAnimation;
class AAnimatableObjectView;
class APulseGrenadeTargetView;
class AAnimatableObject;

// A 0x80-byte, 16-aligned projectile named by the unit's
// "AProjectilePlanktonPulseGrenade" string. It carries a target entity at
// 0x50, a laser-pulse effect at 0x44, a named animation at 0x4C and a second
// effect at 0x5C. Its update traces a line to the first hit and damages the
// entity there, or follows its target when one is set. The code is in
// src/game/AProjectilePlanktonPulseGrenade.cpp.
class AProjectilePlanktonPulseGrenade : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectilePlanktonPulseGrenade();
    virtual ~AProjectilePlanktonPulseGrenade();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateBillboards();
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual TFLOAT GetShadowHeight();

    void Launch(const TVector4 &a_rUnk20);
    void CreateAnimations();
    void SetUp(TINT a_iUnk1, TINT a_iUnk2);

    // Stand-in for a function the original's linker removed. Its -1.0
    // constant stays in .rodata before the vtable.
    TSTRIPPED TFLOAT StrippedNegOne();

    APulseGrenadeTargetView *m_pShooter;     // 0x40: the entity the projectile belongs to
    AAnimatableObjectView *m_pPulse;     // 0x44
    AAnimatableObject *m_pFollowedAnimatable; // 0x48: the animation whose bone the projectile follows
    ANamedAnimation *m_pPulseAnimation;     // 0x4C
    TINT m_iTracksTarget;              // 0x50: the target-tracking flag
    TINT m_iBone;              // 0x54
    TFLOAT m_fScale;            // 0x58
    AParticleSystemGeneric *m_pEffect;  // 0x5C
    AProjectileShadow m_oShadow;      // 0x60
    TFLOAT m_fSpinTime;            // 0x70
    TUINT8 m_aUnk74[0xC];       // 0x74..0x7F
};

inline TFLOAT AProjectilePlanktonPulseGrenade::GetShadowHeight() { return m_fScale; }

#endif
