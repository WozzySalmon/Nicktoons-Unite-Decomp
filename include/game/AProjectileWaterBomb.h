#ifndef GAME_APROJECTILEWATERBOMB_H
#define GAME_APROJECTILEWATERBOMB_H

#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticle.h"
#include "game/AProjectile.h"
#include "game/ANTWorldEntity.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AProjectileShadow.h"

// A 0x70-byte projectile named by the unit's "AProjectileWaterBomb" string.
// It derives from AProjectile, starts two water-spray particles and one
// splash effect, and looks for something to damage as it travels. The code
// is in src/game/AProjectileWaterBomb.cpp.
class AProjectileWaterBomb : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileWaterBomb();
    virtual ~AProjectileWaterBomb();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    // Stand-ins for removed members: their literals are the two words before
    // this class's vtable in the original's .rodata.
    TFLOAT UnkStripped1() TSTRIPPED;
    TFLOAT UnkStripped2() TSTRIPPED;

    ANTWorldEntity *m_pThrower;        // 0x40
    AParticleSystemGeneric *m_pSplashEffect1;          // 0x44: the first splash effect
    AParticle *m_apSprayParticles[2];          // 0x48: the two spray particles
    AParticleSystemGeneric *m_pSplashEffect2;       // 0x50: the second splash effect
    AProjectileShadow m_oShadow;           // 0x54, 0x10 bytes
    TFLOAT m_fTime;                 // 0x64: starts at 0, set to 2 by FireFrom
    TUINT8 m_aUnk68[8];              // 0x68
};

#endif
