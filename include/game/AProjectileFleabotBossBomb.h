#ifndef GAME_APROJECTILEFLEABOTBOSSBOMB_H
#define GAME_APROJECTILEFLEABOTBOSSBOMB_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/AParticle.h"
#include "game/AProjectile.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AProjectileShadow.h"

// A 0x70-byte projectile named by the unit's "AProjectileFleabotBossBomb"
// string: an AProjectile with an owner at 0x40, a splash effect at 0x44, the
// two spray particles at 0x48, a collision count at 0x50, a bone index at
// 0x54, a life/colour at 0x58, a second effect at 0x5C and the water-splash
// helper at 0x60. The code is in src/game/AProjectileFleabotBossBomb.cpp.
class AProjectileFleabotBossBomb : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileFleabotBossBomb();
    virtual ~AProjectileFleabotBossBomb();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual TFLOAT GetShadowHeight() { return m_fSize; }

    // Sets the second vector and the second effect (fn_7F17247C).
    void Launch(const TVector4 &a_rUnk20);
    // Inline; the linker dropped the unit's out-of-line copy.
    void SetBone(TINT a_iBone) TSTRIPPED;

    // Stand-in for a function the original's linker removed. Its -1.0
    // constant stays in .rodata before the vtable.
    TSTRIPPED TFLOAT StrippedNegOne();

    ANTWorldEntityAnimated *m_pHolder;  // 0x40
    AParticleSystemGeneric *m_pEffect;            // 0x44
    AParticle *m_apParticles[2];            // 0x48, 0x4C
    TINT m_iAttachedToBone;                     // 0x50
    TINT m_iBone;                     // 0x54
    TFLOAT m_fSize;                   // 0x58
    AParticleSystemGeneric *m_pImpactEffect;         // 0x5C
    AProjectileShadow m_oShadow;             // 0x60..0x6F
};

inline void AProjectileFleabotBossBomb::SetBone(TINT a_iBone)
{
    m_iAttachedToBone = 1;
    m_iBone = a_iBone;
}

#endif
