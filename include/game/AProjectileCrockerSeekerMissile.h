#ifndef GAME_APROJECTILECROCKERSEEKERMISSILE_H
#define GAME_APROJECTILECROCKERSEEKERMISSILE_H

#include "game/AParticle.h"
#include "game/AProjectile.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk7F16D5C4.h"
#include "game/ABossData.h"

class AProjectileCrockerSeekerMissile;

// The 0x10-byte second base of the seeker missile. It keeps two distances
// computed from the projectile's last and current positions and a flag that
// says whether they have been computed. Its functions keep their addresses'
// names; its unit is game/AProjectileCrockerSeekerMissile.cpp.
class AHomingMissile {
public:
    AHomingMissile();
    AProjectileCrockerSeekerMissile *GetMissile();
    void StartHoming(const TVector4 &a_rVector);
    void UpdateHoming(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, const TVector4 &a_rVector, TFLOAT a_f4);

    TFLOAT m_fPitch; // 0x00
    TFLOAT m_fYaw; // 0x04
    TINT m_iHoming;   // 0x08: set to 1 by StartHoming
    TUINT8 m_aUnk0C[0x4]; // 0x0C..0x0F
};

// A 0x70-byte projectile named by the unit's string: an AProjectile with a
// small distance helper base, two lifetimes at 0x58 and 0x5C, and the effects
// it starts at 0x60, 0x64 and 0x68. Its slot 3 steers it towards a target and
// collides with the entities in its path.
class AProjectileCrockerSeekerMissile : public AProjectile, public AHomingMissile {
    TDECLARE_CLASS();

public:
    AProjectileCrockerSeekerMissile();
    virtual ~AProjectileCrockerSeekerMissile();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    // Stand-in for the empty string the original's .rodata keeps just after
    // "bad_alloc"; the function that used it was removed by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    ANTWorldEntity *m_pShooter; // 0x50: the owner of the projectile (passed to the hit entity as its TObject)
    ANTWorldEntity *m_pTarget; // 0x54: Update reads the vector from its slot 28
    TFLOAT m_fFlyTime;     // 0x58
    TFLOAT m_fTrailTime;     // 0x5C
    AParticleSystemGeneric *m_pEffect1; // 0x60: the effect released by Finish
    AParticleSystemGeneric *m_pEffect2; // 0x64: the effect released by Finish
    AParticle *m_pParticle; // 0x68: the particle released by Finish
    TUINT8 m_aUnk6C[0x4]; // 0x6C..0x6F
};

inline const TCHAR *AProjectileCrockerSeekerMissile::UnkStripped() { return ""; }

#endif
