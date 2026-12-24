#ifndef GAME_APROJECTILECROCKERTOYBLAST_H
#define GAME_APROJECTILECROCKERTOYBLAST_H

#include "game/AProjectile.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "game/AAIJumpTrajectory.h"
#include "toshi/TRef.h"

// A 0xe0-byte projectile named by the unit's "AProjectileCrockerToyBlast"
// string: Crocker's energy blast. It keeps five counted models, a small
// trajectory object at 0x50 and a list of the characters it has hit at 0xAC.
// The code is in src/game/AProjectileCrockerToyBlast.cpp. The virtual
// functions keep AProjectile's slot names; the other functions keep the
// names of their addresses.
class AProjectileCrockerToyBlast : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileCrockerToyBlast();
    virtual ~AProjectileCrockerToyBlast();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateBillboards();
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void LaunchAt(const TVector4 &a_rTarget);
    void UpdateBlast(TFLOAT a_fDeltaTime);
    void HitCharactersInBlast();

    TINT m_iStage;           // 0x40: 0 before launch, 1 in flight, 2 on impact
    ANTWorldEntity *m_pShooter; // 0x44: the owner, set by ACrocker
    TUINT8 m_aUnk48[0x8];     // 0x48..0x4F
    AAIJumpTrajectory m_oUnk50;   // 0x50..0x8F
    TRef<AModelInstance> m_pFlightModel1; // 0x90
    TRef<AModelInstance> m_pFlightModel2; // 0x94
    TRef<AModelInstance> m_pImpactModel1; // 0x98
    TRef<AModelInstance> m_pImpactModel2; // 0x9C
    TRef<AModelInstance> m_pImpactModel3; // 0xA0
    TFLOAT m_fRadius;          // 0xA4: the models' scale and the search radius
    TFLOAT m_fGlowTime;          // 0xA8: the glow's countdown
    ANTWorldEntity *m_apHit[0xD]; // 0xAC..0xDF: null-terminated entity list
};

#endif
