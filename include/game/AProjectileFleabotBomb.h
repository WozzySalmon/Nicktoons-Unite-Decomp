#ifndef GAME_APROJECTILEFLEABOTBOMB_H
#define GAME_APROJECTILEFLEABOTBOMB_H

#include "game/AProjectile.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/TUnk7F1E16F0.h"

// A 0x70-byte projectile named by the unit's "AProjectileFleabotBomb" string:
// an AProjectile with an owner, two particles at 0x48, a particle effect at
// 0x44, another at 0x5C and the small shared helper object at 0x60. Its
// update traces the flight path and makes a surface effect at the first hit.
// The code is in src/game/AProjectileFleabotBomb.cpp.
class AProjectileFleabotBomb : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileFleabotBomb();
    // Makes the bomb follow one of its owner's bones (AMiniFleabot::Unk7F07C2F0).
    void FollowBone(TINT a_iBone)
    {
        m_iUnk50 = 1;
        m_iUnk54 = a_iBone;
    }
    virtual ~AProjectileFleabotBomb();

    virtual void Unk03(TFLOAT a_fDeltaTime);
    virtual void Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Unk06();
    virtual void Unk07();
    virtual TFLOAT Unk08();

    void Unk7F181800(const TVector4 &a_rUnk20);
    TFLOAT UnkStripped(TFLOAT a_fValue) TSTRIPPED;

    ANTWorldEntityAnimated *m_pOwner40; // 0x40
    AParticleSystemGeneric *m_pUnk44;             // 0x44: the particle effect
    AParticle *m_apUnk48[2];            // 0x48, 0x4C: the particles it emits
    TINT m_iUnk50;                      // 0x50: 1 while it follows the owner's bone
    TINT m_iUnk54;                      // 0x54: the model's bone id
    TFLOAT m_fUnk58;                    // 0x58
    AParticleSystemGeneric *m_pUnk5C;          // 0x5C: another particle effect
    TUnk7F1E16F0 m_oUnk60;              // 0x60..0x6F
};

inline TFLOAT AProjectileFleabotBomb::Unk08() { return m_fUnk58; }

#endif
