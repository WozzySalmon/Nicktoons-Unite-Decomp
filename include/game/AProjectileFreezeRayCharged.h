#ifndef GAME_APROJECTILEFREEZERAYCHARGED_H
#define GAME_APROJECTILEFREEZERAYCHARGED_H

#include "game/AProjectile.h"
#include "game/ACrystalCentre.h"
#include "game/AModelInstance.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/TUnk7F183518.h"
#include "game/AOscillatingValue.h"
#include "game/AParticleBurst.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"

// A 0xE0-byte, 16-aligned projectile named by the unit's
// "AProjectileFreezeRayCharged" string. Its two counted models grow with a
// charge controller at 0x4C, an effect timer follows at 0x70, and its update
// traces the ground beneath it to shower the target with shards. The code is
// in src/game/AProjectileFreezeRayCharged.cpp.
class AProjectileFreezeRayCharged : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileFreezeRayCharged();
    virtual ~AProjectileFreezeRayCharged();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateBillboards();
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    // Sets the entity the charge belongs to and starts charging (fn_7F183518).
    void StartCharging(TUnk7F183518 *a_pUnk);
    void UpdateCrystal(TFLOAT a_fDeltaTime);
    void UpdateFlight(TFLOAT a_fDeltaTime);

    // 0x40: the two "fx_snowflake" models (an array: the constructor builds
    // and sets them up in loops).
    TRef<AModelInstance> m_aSnowflakes[2];
    TUnk7F183518 *m_pCharger;           // 0x48: the owner of the charge
    AOscillatingValue m_oPulse;            // 0x4C: the two models' charge controller
    ACrystalCentre *m_pCrystals;         // 0x64
    TINT m_iChargeState;                    // 0x68: 0 idle, 1 charging, 2 finished
    TUINT8 m_aUnk6C[4];               // 0x6C
    AParticleBurst m_oChargeBurst;            // 0x70: the charge effect's timer
    TUINT8 m_aUnkC4[0xC];             // 0xC4..0xCF
    AParticleSystemGeneric *m_pChargeEffect;        // 0xD0: the charge effect
    TUINT8 m_aUnkD4[0xC];             // 0xD4..0xDF
};

#endif
