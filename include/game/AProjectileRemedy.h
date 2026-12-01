#ifndef GAME_APROJECTILEREMEDY_H
#define GAME_APROJECTILEREMEDY_H

#include "game/AParticle.h"
#include "game/AProjectile.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"

// A 0x60-byte projectile named by the unit's "AProjectileRemedy" string:
// an AProjectile with a countdown at 0x40, a particle effect at 0x44 and the
// particle it emits at 0x4C. When the countdown runs out it releases both and
// calls the parent's release. The code is in src/game/AProjectileRemedy.cpp.
class AProjectileRemedy : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileRemedy();
    virtual ~AProjectileRemedy();

    virtual void Unk03(TFLOAT a_fDeltaTime) __asm__("fn_7F1894AC");
    virtual void Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20) __asm__("fn_7F1892DC");
    virtual void Unk06() __asm__("fn_7F18940C");
    virtual void Unk07() __asm__("fn_7F189478");

    TFLOAT m_fUnk40;            // 0x40: 1 at Unk05, counts down in Unk03
    AParticleSystemGeneric *m_pUnk44;     // 0x44: the particle effect
    TUINT8 m_aUnk48[4];         // 0x48
    AParticle *m_pUnk4C;        // 0x4C: the particle the effect emits
    TUINT8 m_aUnk50[0x10];      // 0x50: padding to 0x60
};

#endif
