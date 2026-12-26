#ifndef GAME_APROJECTILECROCKERSPAWNGRUNT_H
#define GAME_APROJECTILECROCKERSPAWNGRUNT_H

#include "game/AProjectile.h"
#include "game/AModelInstance.h"
#include "game/AAIJumpTrajectory.h"
#include "toshi/TRef.h"

// A 0xA0-byte projectile named by the unit's class string: it fires two
// "fx_crockerspawngrenade" model instances along a computed trajectory and
// releases them before calling AProjectile's update. The code is in
// src/game/AProjectileCrockerSpawnGrunt.cpp.
class ACrocker;

class AProjectileCrockerSpawnGrunt : public AProjectile {
    TDECLARE_CLASS();

public:    AProjectileCrockerSpawnGrunt();
    virtual ~AProjectileCrockerSpawnGrunt();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateBillboards();
    virtual void FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void LaunchAt(const TVector4 &a_rUnk);

    ACrocker *m_pShooter;           // 0x40
    AAIJumpTrajectory m_oJump;        // 0x50
    TRef<AModelInstance> m_pModel1; // 0x90
    TRef<AModelInstance> m_pModel2; // 0x94
};

#endif
