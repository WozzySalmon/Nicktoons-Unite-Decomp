#ifndef GAME_APROJECTILEREMEDY_H
#define GAME_APROJECTILEREMEDY_H

#include "game/AParticle.h"
#include "game/AProjectile.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"

// A 0x60-byte projectile named by the unit's "AProjectileRemedy" string:
// an AProjectile with a countdown at 0x40, a particle effect at 0x44 and the
// particle it emits at 0x4C. When the countdown runs out it releases both and
// calls the parent's release. The code is in src/game/AProjectileRemedy.cpp.
class AProjectileRemedy : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileRemedy();
    virtual ~AProjectileRemedy();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    TFLOAT m_fTimeLeft;            // 0x40: 1 at FireFrom, counts down in Update
    AParticleSystemGeneric *m_pEffect;     // 0x44: the particle effect
    TUINT8 m_aUnk48[4];         // 0x48
    AParticle *m_pParticle;        // 0x4C: the particle the effect emits
    TUINT8 m_aUnk50[0x10];      // 0x50: padding to 0x60
};

#endif
