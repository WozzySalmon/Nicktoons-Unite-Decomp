#ifndef GAME_APROJECTILEGRUNTBOMB_H
#define GAME_APROJECTILEGRUNTBOMB_H

#include "game/AParticle.h"
#include "game/AProjectile.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AProjectileShadow.h"

class ANTCharEntity;
class TPString8;

// A 0x80-byte projectile named by the unit's "AProjectileGruntBomb" string.
// It derives from AProjectile (a T2GenericDList::Node at 0 and a TObject at
// +8). FireFrom starts a particle effect with two particles, Update steers them
// and traces for a hit, and Finish releases them. The code is in
// src/game/AProjectileGruntBomb.cpp.
class AProjectileGruntBomb : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileGruntBomb();
    virtual ~AProjectileGruntBomb();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual TFLOAT GetShadowHeight() { return m_fPhase; }

    void Launch(const TVector4 &a_rVelocity);
    void SetFuseSound(TBOOL a_bStart);
    void UpdateFusePitch(TFLOAT a_fDeltaTime);

    // Stand-ins for functions the original's linker removed. The constant
    // of the second one stays in .rodata before the vtable.
    TSTRIPPED TFLOAT StrippedConstant();
    TSTRIPPED TFLOAT StrippedNegOne();

    // Attaches the bomb to the thrower's bone.
    void SetBone(TINT a_iBone) TSTRIPPED;

    ANTCharEntity *m_pShooter;       // 0x40: the entity that fired the projectile
    AParticleSystemGeneric *m_pEffect;     // 0x44: the particle effect
    AParticle *m_apParticles[2];       // 0x48, 0x4C: its two particles
    TINT m_iTrailActive;                 // 0x50: a second effect is active
    TINT m_iBone;                 // 0x54: the model joint
    TFLOAT m_fPhase;               // 0x58: the effect's phase
    AParticleSystemGeneric *m_pImpactEffect;     // 0x5C: the impact effect
    AProjectileShadow m_oShadow;         // 0x60
    TINT m_iSound;                 // 0x70: the looping sound
    TINT m_iSoundPlaying;                 // 0x74: whether it is playing
    TFLOAT m_fSoundPitch; // 0x78: its pitch
    TUINT8 m_aUnk7C[4];            // 0x7C..0x7F
};

inline TFLOAT AProjectileGruntBomb::StrippedConstant() { return m_fPhase; }

inline void AProjectileGruntBomb::SetBone(TINT a_iBone)
{
    m_iTrailActive = 1;
    m_iBone = a_iBone;
}

#endif
