#ifndef GAME_APROJECTILEGHOSTRAGEVORTEX_H
#define GAME_APROJECTILEGHOSTRAGEVORTEX_H

#include "game/AProjectile.h"
#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "game/ANTWorldEntity.h"
#include "game/AWeaponWaterSprayImpl.h"

// A 0x70-byte projectile named by the unit's "AProjectileGhostRageVortex"
// string: an AProjectile with two ghost-blower models, an effect, and a
// three-stage animation/timer driven by Update. The code is in
// src/game/AProjectileGhostRageVortex.cpp.
class AProjectileGhostRageVortex : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileGhostRageVortex();
    virtual ~AProjectileGhostRageVortex();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual void StartRage(ANTWorldEntity *a_pEntity, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3);

    void SetStage(TINT a_iState);

    TRef<AModelInstance> m_apBlowers[2]; // 0x40: the two blower models
    AParticleEmitter *m_pEffect;        // 0x48: the particle effect
    ANTWorldEntity *m_pFollowed;         // 0x4C: the entity whose position it follows
    TFLOAT m_afStageDurations[3];              // 0x50: the stages' durations
    TINT m_iStage;                    // 0x5C: the stage, -1 when stopped
    TFLOAT m_fStageTime;                  // 0x60: the stage's timer
    TINT m_iSound;                    // 0x64: the sound effect, -1 when none
    TUINT8 m_aUnk68[8];               // 0x68..0x6F
};

#endif
