#ifndef GAME_APROJECTILEAIRBLASTGRENADE_H
#define GAME_APROJECTILEAIRBLASTGRENADE_H

#include "game/AProjectile.h"
#include "game/AProjectileAirBlastVortex.h"
#include "game/AModelInstance.h"
#include "game/AParticleBurst.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TRef.h"

class AParticleSystemGeneric;
// A 0xD0-byte projectile named by the unit's "AProjectileAirBlastGrenade"
// string: a Jimmy air-blast grenade with a sphere and a glow model, an air
// blast effect, and two update stages (flying and falling). The code is in
// src/game/AProjectileAirBlastGrenade.cpp. The virtual functions keep the names
// of AProjectile's slots.
class ANTWorldEntity;
class AProjectileAirBlastGrenade : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileAirBlastGrenade();
    virtual ~AProjectileAirBlastGrenade();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateBillboards();
    virtual void FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void Start(ANTWorldEntity *a_pThrower, TINT a_iAttackType, TFLOAT a_fModelScale);
    void UpdateFlight(TFLOAT a_fDeltaTime);
    void UpdateExplosion(TFLOAT a_fDeltaTime);

    TRef<AModelInstance> m_refSphere;    // 0x40: "jimmy_wpnsphere"
    TRef<AModelInstance> m_refGlow;    // 0x44: "jimmy_weaponglow"
    ANTWorldEntity *m_pThrower;         // 0x48: the entity that threw it (its TObject, collision object and height are read)
    TFLOAT m_fCountdown;                  // 0x4C: countdown
    TFLOAT m_fModelScale;                  // 0x50: model scale
    TINT m_iStage;                    // 0x54: stage, 1 while flying, 2 after a hit
    TUINT8 m_aUnk58[0x8];             // 0x58..0x5F
    AParticleBurst m_oEffect;           // 0x60
    TUINT8 m_aUnkB4[0xC];             // 0xB4..0xBF
    AProjectileAirBlastVortex *m_pVortex; // 0xC0: a vortex from the manager
    AParticleSystemGeneric *m_pEffect;                   // 0xC4: the particle effect
    TINT m_iAttackType;                    // 0xC8: 0x64 for Jimmy's type
    TFLOAT m_fBlastRadius;                  // 0xCC
};

#endif
