#ifndef GAME_APROJECTILEDOOMSDAYLASER_H
#define GAME_APROJECTILEDOOMSDAYLASER_H

#include "game/AProjectile.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AProjectileShadow.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"

class ANamedAnimation;
class ANTCharEntity;
class ANTWorldEntity;
class ACollisionObject;

// A 0xE0-byte projectile named by the unit's "AProjectileDoomsdayLaser"
// string. The code is in src/game/AProjectileDoomsdayLaser.cpp.
class AProjectileDoomsdayLaser : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileDoomsdayLaser(TINT a_iPool, TINT a_iNormalFilter, TINT a_iPhasedFilter);
    virtual ~AProjectileDoomsdayLaser();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateBillboards();
    virtual void FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual TFLOAT GetShadowHeight();
    virtual TFLOAT GetShadowScale();
    virtual TINT IsPhased();
    virtual void SetPhased(TINT a_iPhased);

    ACollisionObject *CheckHit(TINT a_iUnk);
    void CreateAnimations();

    TRef<AModelInstance> m_pModel; // 0x40
    AAnimatableObject *m_pMissile;   // 0x44
    ANamedAnimation *m_pMissileAnimation;        // 0x48
    AParticleEmitter *m_pTrail;     // 0x4C
    TFLOAT m_fSpiralAngle;               // 0x50
    TFLOAT m_fSpiralOffset;               // 0x54
    TFLOAT m_fStartDelay;               // 0x58
    TUINT8 m_aUnk5C[4];            // 0x5C
    TMatrix44 m_mStart;            // 0x60
    TFLOAT m_fSpiralDistance;               // 0xA0
    ANTCharEntity *m_pShooter;       // 0xA4
    TINT m_iShotState;                 // 0xA8
    TFLOAT m_fTime;               // 0xAC
    TVector4 m_vLastPosition;             // 0xB0
    TINT m_iPhased;                 // 0xC0
    TINT m_iNormalFilter;                 // 0xC4
    TINT m_iPhasedFilter;                 // 0xC8
    AProjectileShadow m_oShadow;         // 0xCC
    TUINT8 m_aUnkDC[4];            // 0xDC
};

#endif
