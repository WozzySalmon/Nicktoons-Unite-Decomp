#ifndef GAME_APROJECTILEGHOSTFIST_H
#define GAME_APROJECTILEGHOSTFIST_H

#include "game/AAnimationBreakpointParticles.h"
#include "game/AProjectile.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "game/ARibbonParticlesView.h"
#include "game/AGameplayData.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

// The ghost fist's hit projectile (0xF0 bytes), named by the unit's
// "AProjectileGhostFist" string. It is an AProjectile (constructor id 13)
// with a ribbon effect at +0xD0 and a particle effect at +0xD4; its update
// moves the ribbon's sample points along a quaternion-rotated line. No
// Toshi decomp has this class, so its own functions keep their addresses'
// names. The code is in src/game/AProjectileGhostFist.cpp.
class AProjectileGhostFist : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileGhostFist();
    virtual ~AProjectileGhostFist();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void SetUp(void *a_pEntity, TINT a_iUnk1, TINT a_iUnk2);
    void SetHand(TINT a_iUnk);
    void RollMatrix(TFLOAT a_fValue);
    void SetOffset(const TVector4 &a_rVec);
    void SetSpiral(TFLOAT a_fValue1, TFLOAT a_fValue2);
    void SetSpiralSpeed(TFLOAT a_fValue);

    TFLOAT m_fTime;              // 0x40: -1.0 at construction, 1.0 at SetUp
    void *m_pVictim;               // 0x44: the entity being hit
    TINT m_iUnk48;                // 0x48
    TINT m_iKind;                // 0x4C: the flag selecting the speed and effect name
    TFLOAT m_fSpeedScale;              // 0x50
    TUINT8 m_aUnk54[0xC];         // 0x54
    TMatrix44 m_oMatrix;            // 0x60
    TFLOAT m_fSpiralAngle;              // 0xA0
    TUINT8 m_aUnkA4[0xC];         // 0xA4
    TVector4 m_vSpiralOffset;            // 0xB0
    TVector4 m_vVictimPosition;            // 0xC0
    ARibbonParticlesEffectView *m_pRibbonEffect; // 0xD0: the ribbon effect
    AParticleEmitter *m_pEffect;    // 0xD4: the particle effect
    TINT m_iSpiralBackwards;                // 0xD8
    TFLOAT m_fSpiralStart;              // 0xDC
    TFLOAT m_fSpiralEnd;              // 0xE0
    TFLOAT m_fSpiralSpeed;              // 0xE4
    TUINT8 m_aUnkE8[0x8];         // 0xE8
};

#endif
