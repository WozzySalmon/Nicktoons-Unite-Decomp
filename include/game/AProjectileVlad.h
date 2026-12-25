#ifndef GAME_APROJECTILEVLAD_H
#define GAME_APROJECTILEVLAD_H

#include "game/AModelInstance.h"
#include "game/AProjectile.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimatableObject.h"
#include "game/ATimmyWeapon.h"
#include "game/AProjectileShadow.h"
#include "toshi/TRef.h"

// A 0x90-byte projectile named by the unit's "AProjectileVlad" string. It
// starts a charge effect, seeks a target and spawns two rings. Its code is in
// src/game/AProjectileVlad.cpp.
class AActor;

class AProjectileVlad : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileVlad();
    virtual ~AProjectileVlad();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateBillboards();
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    // Slot 11 (fn_7F174A54): AActor passes itself when it fires one.
    virtual void SetActor(AActor *a_pActor);

    void StartImpactEffects(const TVector4 &a_rPosition);
    void UpdateImpactRing(TFLOAT a_fDeltaTime, TINT a_iIndex);
    void CreateAnimations();

    AActor *m_pActor;                 // 0x40: the actor that fired it (slot 11)
    TINT m_iStage;                    // 0x44: 1 after FireFrom, 2 after a hit
    AAnimatableObject *m_pChargeAnimatable;      // 0x48: the charge effect (named animations + model)
    ANamedAnimation *m_pChargeAnimation;           // 0x4C
    TRef<AModelInstance> m_apModels1[2]; // 0x50
    TUINT8 m_aUnk58[4];                 // 0x58
    TRef<AModelInstance> m_apModels2[2]; // 0x5C
    TFLOAT m_afSpreadTimes[2];              // 0x64
    TFLOAT m_afRingScales[2];              // 0x6C
    AParticleSystemGeneric *m_pSpawnEffect;        // 0x74: the spawn effect
    AProjectileShadow m_oShadow;            // 0x78
    TFLOAT m_fChargeTime;                  // 0x88: the charge time
    TUINT8 m_aUnk8C[4];               // 0x8C
};

inline void AProjectileVlad::SetActor(AActor *a_pActor) { m_pActor = a_pActor; }

#endif
