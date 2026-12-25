#ifndef GAME_APROJECTILECLEFT_H
#define GAME_APROJECTILECLEFT_H

#include "game/AProjectile.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TMatrix44.h"

class ANTWorldEntity;

// A 0x580-byte projectile named by the unit's "AProjectileCleft" string.
// It traces a path towards the projectile's target, starting a particle
// effect and steering up to twenty emitted particles with identity matrices
// at 0x70. The code is in src/game/AProjectileCleft.cpp.
class AProjectileCleft : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileCleft();
    virtual ~AProjectileCleft();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void SetUp(TFLOAT a_fTimeLeft, void *a_pShooter);

    ANTWorldEntity *m_pShooter;          // 0x40
    TFLOAT m_fTimeLeft;                   // 0x44
    TFLOAT m_fTrailTime;                   // 0x48
    TUINT8 m_aUnk4C[4];                // 0x4C
    TVector4 m_vLastFireCrack;                 // 0x50
    TINT m_iHasFireCrack;                     // 0x60
    AParticleEmitter *m_pEffect;         // 0x64: the projectile's effect
    TFLOAT m_fEmitRemainder;                   // 0x68
    TUINT8 m_aUnk6C[4];                // 0x6C
    TMatrix44 m_aMatrices[20];         // 0x70: one per emitted particle
    TINT m_iNextMatrix;                    // 0x570: the next matrix's index
    TUINT8 m_aUnk574[0xC];             // 0x574..0x57F

    // Stand-in for a removed inline function: its -1.0f is in this unit's
    // .rodata after FireFrom's 0.0f.
    static TFLOAT UnkStripped() TSTRIPPED;
};


#endif
