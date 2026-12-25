#ifndef GAME_APROJECTILEWATERCANNON_H
#define GAME_APROJECTILEWATERCANNON_H

#include "game/AProjectile.h"
#include "game/AModelInstance.h"
#include "game/AEntityHash.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"

// A 0x60-byte projectile named by the unit's "AProjectileWaterCannon" string:
// an AProjectile with a state at 0x54, a lifetime at 0x50, a counted model
// instance at 0x48, an effect at 0x44 and a speed at 0x4C. Its first update
// traces a line for a target and then homes in on it; its second update
// shrinks the water spray's scale. The code is in
// src/game/AProjectileWaterCannon.cpp.
class AProjectileWaterCannon : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileWaterCannon();
    virtual ~AProjectileWaterCannon();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void HitPlayersNearby(const TVector4 &a_rPosition);
    void UpdateSplash(TFLOAT a_fDeltaTime);

    TINT m_iUnk40;          // 0x40: stored as an integer zero
    AParticleSystemGeneric *m_pEffect; // 0x44: the particle effect
    TRef<AModelInstance> m_pModel; // 0x48: the counted model instance
    TFLOAT m_fSplashOpacity;        // 0x4C: -1 at construction
    TFLOAT m_fTimeLeft;        // 0x50: lifetime, -1 at construction
    TINT m_iStage;          // 0x54: 0, 1 (tracing) or 2 (shrinking)
    TUINT8 m_aUnk58[8];     // 0x58..0x5F
};

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 g_strHarvesterCannonExplosion __asm__("g_strHarvesterCannonExplosion");
extern TPString8 g_strHarvesterWaterCannon __asm__("g_strHarvesterWaterCannon");

#endif
