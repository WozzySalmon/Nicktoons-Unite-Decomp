#ifndef GAME_APROJECTILEVLADFASTATTACKMISSILE_H
#define GAME_APROJECTILEVLADFASTATTACKMISSILE_H

#include "game/AProjectile.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ABossData.h"
#include "game/AProjectileShadow.h"
#include "game/AOscillatingValue.h"
#include "game/AGlowController.h"
#include "toshi/TPString8.h"
#include "game/AMissileEffect.h"

// A 0x150-byte projectile named by the unit's "AProjectileVladFastAttackMissile"
// string. It owns an effect and its particle at 0x48/0x4C, two helpers at
// 0x50/0x60, a second effect at 0x78 and a larger helper at 0x80. Its timer
// at 0x140 either ends the projectile or traces a collision for the next
// particle. The code is in src/game/AProjectileVladFastAttackMissile.cpp.
class AProjectileVladFastAttackMissile : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileVladFastAttackMissile();
    virtual ~AProjectileVladFastAttackMissile();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void OnLifeTimeEnd();
    virtual TFLOAT GetShadowHeight();

    void SetUp(TINT a_iUnk44, TINT a_iUnk144);
    void UpdateExplosion(TFLOAT a_fDeltaTime);
    void StopEffects();
    void UpdateFlight(TFLOAT a_fDeltaTime);

    // Stand-in for the four zero bytes after "bad_alloc" in this unit's
    // .rodata, left by an inline function the original linker removed.
    const TCHAR *UnkStripped() TSTRIPPED;

    TINT m_iHasHit;                  // 0x40
    TINT m_iShotKind;                  // 0x44
    AParticle *m_pParticle;            // 0x48
    AParticleSystemGeneric *m_pEffect;         // 0x4C
    AProjectileShadow m_oShadow;          // 0x50
    AOscillatingValue m_oPulse;          // 0x60 (0x18 bytes)
    AParticleSystemGeneric *m_pTrail;      // 0x78
    TUINT8 m_aUnk7C[4];             // 0x7C
    AMissileEffect m_oShockwave;       // 0x80
    TFLOAT m_fFlyTime;               // 0x140
    TINT m_iHitSound;                 // 0x144
    TUINT8 m_aUnk148[8];            // 0x148
};

inline const TCHAR *AProjectileVladFastAttackMissile::UnkStripped() { return ""; }

#endif
