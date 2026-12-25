#ifndef GAME_APROJECTILEFLAREFALLING_H
#define GAME_APROJECTILEFLAREFALLING_H

#include "game/AProjectile.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AProjectileShadow.h"
#include "game/AScreenRingEffect.h"

// A 0x70-byte, 16-aligned projectile named by the unit's
// "AProjectileFlareFalling" string: an AProjectile with a life at 0x58, a
// particle at 0x44 and an effect at 0x48. It moves its second vector against
// -4 times the frame time, asks the collision code for a hit along the
// movement, and picks the particle's alpha and size from its life. Its last
// two slots return the particle's alpha and a radius. The code is in
// src/game/AProjectileFlareFalling.cpp.
class AProjectileFlareFalling : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileFlareFalling();
    virtual ~AProjectileFlareFalling();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual TFLOAT GetShadowHeight();
    virtual TFLOAT GetShadowScale();

    // The search after a collision, in Update. Its argument is unused there.
    void IgniteNearby(TFLOAT a_fUnk);
    // Stand-in for a stripped inline whose -1.0f follows GetShadowScale's constants.
    static TFLOAT UnkStripped() TSTRIPPED;

    TINT m_iFalling;              // 0x40: 0 until FireFrom, cleared by Finish
    AParticle *m_pFlame;        // 0x44: the particle whose colour/size is set
    AParticleSystemGeneric *m_pFlameEffect;     // 0x48: the effect the particle comes from
    ADoubleRingEffect m_oUnk4C;      // 0x4C
    TFLOAT m_fTimeLeft;            // 0x58: 4 at FireFrom, counts down in Update
    AProjectileShadow m_oShadow;      // 0x5C
    TINT m_iToggle;              // 0x6C: toggled on each Update
};

#endif
