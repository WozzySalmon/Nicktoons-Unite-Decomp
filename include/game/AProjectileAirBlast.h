#ifndef GAME_APROJECTILEAIRBLAST_H
#define GAME_APROJECTILEAIRBLAST_H

#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ANTWorldEntity.h"
#include "game/AProjectile.h"

// A 0x60-byte, 16-aligned projectile named by the unit's
// "AProjectileAirBlast" string: Jimmy's air-blast cone. It owns an
// AAnimatableObject and a named animation, follows a target matrix while it
// is alive and traces a cone through the world as its timer runs down. The
// code is in src/game/AProjectileAirBlast.cpp. The virtual functions keep the
// names of AProjectile's slots; the other two are named after their addresses.
class AProjectileAirBlast : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileAirBlast();
    virtual ~AProjectileAirBlast();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void Start(ANTWorldEntity *a_pEntity, TINT a_iUnk2, const TMatrix44 &a_rcTransform);
    void CreateAnimations();

    AAnimatableObject *m_pAnimatable;       // 0x40: the animated model
    ANamedAnimation *m_pAnimation;            // 0x44: the named animation
    TINT m_iFollowsTarget;                     // 0x48: whether the blast follows a target
    ANTWorldEntity *m_pHolder;          // 0x4C: the entity holding the weapon
    TINT m_iMuzzleBone;                     // 0x50: bone index of the muzzle
    TFLOAT m_fTimeLeft;                   // 0x54: remaining time
    TFLOAT m_fDuration;                   // 0x58: total time
    TFLOAT m_fConeScale;                   // 0x5C: cone scale
};

#endif
