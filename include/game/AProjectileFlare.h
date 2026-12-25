#ifndef GAME_APROJECTILEFLARE_H
#define GAME_APROJECTILEFLARE_H

#include "game/AProjectile.h"
#include "game/AParticleManager.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AParticle.h"
#include "game/AProjectileManager.h"
#include "game/AProjectileShadow.h"
#include "game/AScreenRingEffect.h"
#include "game/ACollisionManager2.h"

class TVector4;

// A 0xD0-byte projectile named by the unit's "AProjectileFlare" string: an
// AProjectile that follows a decaying direction, emits a flame effect and
// searches for things to burn when it stops. The code is in
// src/game/AProjectileFlare.cpp.
class AProjectileFlare : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileFlare();
    virtual ~AProjectileFlare();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual TFLOAT GetShadowHeight();

    void SpawnFallingFlares();
    void StopEffects();
    void SpawnExplosion();
    void IgniteNearby(TFLOAT a_fRadius);

    // Sets up a flare: the firing entity, whether the gun was charged and the
    // flare's level (AWeaponFlareGun and SpawnFallingFlares both read every
    // argument before the first store, as an inline call does).
    void SetUp(ANTWorldEntity *a_pShooter, TINT a_iCharged, TINT a_iLevel) TSTRIPPED;

    ANTWorldEntity *m_pShooter;    // 0x40
    AParticle *m_pFlame;             // 0x44: the flame's particle
    AParticleSystemGeneric *m_pFlameEffect;          // 0x48: the flame effect
    AParticleSystemGeneric *m_pEffect1;        // 0x4C: a flame particle
    AParticleSystemGeneric *m_pEffect2;        // 0x50
    TFLOAT m_fSpiralAngle;                  // 0x54
    TUINT8 m_aUnk58[8];               // 0x58..0x5F
    TVector4 m_vFlamePosition;                // 0x60
    ADoubleRingEffect m_oRings;            // 0x70
    TINT m_iFlareState;                    // 0x7C
    TFLOAT m_fBoostTime;                  // 0x80
    TINT m_iCharged;                    // 0x84: fired with a charged gun
    AProjectileShadow m_oShadow;            // 0x88
    TUINT8 m_aUnk98[8];               // 0x98..0x9F
    TVector4 m_vDirection;                // 0xA0
    TINT m_iLevel;                    // 0xB0
    TINT m_iHasTarget;                    // 0xB4
    TUINT8 m_aUnkB8[8];               // 0xB8..0xBF
    TVector4 m_vTargetPosition;                // 0xC0
};

inline void AProjectileFlare::SetUp(ANTWorldEntity *a_pShooter, TINT a_iCharged, TINT a_iLevel)
{
    m_pShooter = a_pShooter;
    m_iCharged = a_iCharged;
    m_iLevel = a_iLevel;
    m_iHasTarget = 0;
}

#endif
