#ifndef GAME_APROJECTILEFLEABOTBOMB_H
#define GAME_APROJECTILEFLEABOTBOMB_H

#include "game/AProjectile.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AProjectileShadow.h"

// A 0x70-byte projectile named by the unit's "AProjectileFleabotBomb" string:
// an AProjectile with an owner, two particles at 0x48, a particle effect at
// 0x44, another at 0x5C and the small shared helper object at 0x60. Its
// update traces the flight path and makes a surface effect at the first hit.
// The code is in src/game/AProjectileFleabotBomb.cpp.
class AProjectileFleabotBomb : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileFleabotBomb();
    virtual ~AProjectileFleabotBomb();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual TFLOAT GetShadowHeight();

    void Launch(const TVector4 &a_rUnk20);
    // Stand-in for a function the original's linker removed. Its -1.0
    // constant stays in .rodata before the vtable.
    TSTRIPPED TFLOAT StrippedNegOne();

    ANTWorldEntityAnimated *m_pShooter; // 0x40
    AParticleSystemGeneric *m_pEffect;             // 0x44: the particle effect
    AParticle *m_apParticles[2];            // 0x48, 0x4C: the particles it emits
    TINT m_iHeld;                      // 0x50: 1 while it follows the owner's bone
    TINT m_iBone;                      // 0x54: the model's bone id
    TFLOAT m_fSize;                    // 0x58
    AParticleSystemGeneric *m_pImpactEffect;          // 0x5C: another particle effect
    AProjectileShadow m_oShadow;              // 0x60..0x6F
};

inline TFLOAT AProjectileFleabotBomb::GetShadowHeight() { return m_fSize; }

#endif
