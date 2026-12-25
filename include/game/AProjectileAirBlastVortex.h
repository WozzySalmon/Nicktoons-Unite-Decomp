#ifndef GAME_APROJECTILEAIRBLASTVORTEX_H
#define GAME_APROJECTILEAIRBLASTVORTEX_H

#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "game/AProjectile.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AModelManager.h"
#include "game/AWanderingOffset.h"
#include "game/AKeyframedValue.h"
#include "game/AKeyframedSpeed.h"

// A 0x170-byte projectile that follows the player around in a vortex: two
// models (the "fx_vortexblowerpart01"/"02" strings), two keyframed values, a
// small simulation object, a transform and the particle effect it drives.
// The code is in src/game/AProjectileAirBlastVortex.cpp. The virtual slots
// come from AProjectile's vtable; slot 11 is this class's own.
class AProjectileAirBlastVortex : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileAirBlastVortex();
    virtual ~AProjectileAirBlastVortex();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual void StartAt(const TMatrix44 &a_rcTransform);

    TRef<AModelInstance> m_aModels[2]; // 0x40
    AKeyframedValue m_oFade;             // 0x48
    AKeyframedSpeed m_oColourKeys;              // 0x8C..0xBF
    TINT m_iStage;                     // 0xC0: the active stage
    TUINT8 m_aUnkC4[0xC];              // 0xC4..0xCF
    AWanderingOffset m_oWander;             // 0xD0
    TUINT8 m_aUnk114[0xC];             // 0x114
    TMatrix44 m_matStartTransform;             // 0x120
    AParticleEmitter *m_pEffect;        // 0x160: the particle effect
    TINT m_iSound;                    // 0x164: its sound
    TUINT8 m_aUnk168[0x8];             // 0x168
};

#endif
