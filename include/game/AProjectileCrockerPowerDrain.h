#ifndef GAME_APROJECTILECROCKERPOWERDRAIN_H
#define GAME_APROJECTILECROCKERPOWERDRAIN_H

#include "game/AProjectile.h"
#include "game/AModelInstance.h"
#include "game/AParticleBurst.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"

class ANTWorldEntity;
class APlayerEntity;
class AParticle;
class AParticleSystemGeneric;

// A 0x140-byte projectile named by the unit's string: Crocker's power-drain
// missile ("crocker_missile"). It flies and steers until it hits something
// or its time runs out (state 1), then grows two "fx_spawnring" rings where
// it landed, hurts the players on the ground near it and starts a burst
// effect (state 2), and removes itself once the rings have faded and the
// burst is over (state 3). The code is in
// src/game/AProjectileCrockerPowerDrain.cpp. The virtual functions keep
// AProjectile's slot names; the others keep their addresses' names.
class AProjectileCrockerPowerDrain : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileCrockerPowerDrain();
    virtual ~AProjectileCrockerPowerDrain();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    // Stand-in for the unreferenced -1.0f after the last function's
    // constants: the function that used it was removed by the linker.
    static TFLOAT UnkStripped() TSTRIPPED;

    // Stops the trail and glow effects.
    void StopEffects();
    // Grows ring a_iIndex and fades it out.
    void UpdateRing(TFLOAT a_fDeltaTime, TINT a_iIndex);
    // Hits the players standing on the ground near the projectile.
    void HitPlayersNearby();
    // Steers the velocity towards m_vSteerDirection in the model's own axes.
    void SteerVelocity(TFLOAT a_fDeltaTime);
    // Sets the velocity and the direction it steers towards.
    void SetVelocity(const TVector4 &a_rVelocity);

    TINT m_iState;                   // 0x40: 1 flying, 2 and 3 after the hit
    ANTWorldEntity *m_pOwner;        // 0x44: the entity that fired it
    APlayerEntity *m_pHitPlayer;     // 0x48: the player it hit
    AParticleSystemGeneric *m_pHitEffect; // 0x4C: the hit's effect
    AParticleSystemGeneric *m_pTrail; // 0x50: the trail
    AParticle *m_pGlow;             // 0x54: the glow particle
    TRef<AModelInstance> m_oModel;   // 0x58: "crocker_missile"
    TINT m_iStarBone;                // 0x5C: the model's "ch_locator_star"
    TFLOAT m_fTime;                  // 0x60
    TUINT8 m_aUnk64[0xC];            // 0x64..0x6F
    AParticleBurst m_oBurst;           // 0x70
    TUINT8 m_aUnkC4[0xC];            // 0xC4..0xCF
    TMatrix44 m_oHitMatrix;          // 0xD0: the hit effect's particle reads it
    TRef<AModelInstance> m_aRings[2]; // 0x110: "fx_spawnring"
    TFLOAT m_afRingTimes[2];         // 0x118: fade-out times
    TFLOAT m_afRingScales[2];        // 0x120
    TUINT8 m_aUnk128[0x8];           // 0x128..0x12F
    TVector4 m_vSteerDirection;              // 0x130: the direction it steers towards
};

#endif
