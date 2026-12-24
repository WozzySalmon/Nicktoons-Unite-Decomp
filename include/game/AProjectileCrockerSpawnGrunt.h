#ifndef GAME_APROJECTILECROCKERSPAWNGRUNT_H
#define GAME_APROJECTILECROCKERSPAWNGRUNT_H

#include "game/AProjectile.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F170758.h"
#include "game/AAIJumpTrajectory.h"
#include "toshi/TRef.h"

// A 0xA0-byte projectile named by the unit's class string: it fires two
// "fx_crockerspawngrenade" model instances along a computed trajectory and
// releases them before calling AProjectile's update. The code is in
// src/game/AProjectileCrockerSpawnGrunt.cpp.
class AProjectileCrockerSpawnGrunt : public AProjectile {
    TDECLARE_CLASS();

public:    AProjectileCrockerSpawnGrunt(); // fn_7F1703B4
    virtual ~AProjectileCrockerSpawnGrunt();

    virtual void Unk03(TFLOAT a_fDeltaTime);
    virtual void Unk04();
    virtual void Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Unk06();
    virtual void Unk07();

    void Unk7F170C28(const TVector4 &a_rUnk);

    TUnk7F170758 *m_pUnk40;       // 0x40
    TUINT8 m_aUnk44[0xC];         // 0x44..0x4F
    AAIJumpTrajectory m_oUnk50;        // 0x50
    TRef<AModelInstance> m_pUnk90; // 0x90
    TRef<AModelInstance> m_pUnk94; // 0x94
    TUINT8 m_aUnk98[8];           // 0x98..0x9F
};

#endif
