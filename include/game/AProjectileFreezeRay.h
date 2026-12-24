#ifndef GAME_APROJECTILEFREEZERAY_H
#define GAME_APROJECTILEFREEZERAY_H

#include "game/AProjectile.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ACollisionManager2.h"
#include "game/AGameplayData.h"
#include "game/AIceCubeManager.h"
#include "game/ACrystalPool.h"
#include "game/TUnk7F180558.h"
#include "game/ACollisionFunctor.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRandom.h"

// The object at AProjectileFreezeRay+0x40. Only the collision mask at +0x20
// is read by this unit; its own unit is still the original's code.
class TUnk7F1820F8Obj {
public:
    TUINT8 m_aUnk00[0x20]; // 0x0..0x1F
    void *m_pCollision;        // 0x20: the collision filter
};

class APropTrigger;
class AProjectileFreezeRay;

#include "game/APropTrigger.h"
#include "toshi/TMemory.h"

// A 0x480-byte, 16-aligned projectile named by the unit's
// "AProjectileFreezeRay" string. It traces the region between its position
// and its target, emits a particle effect on a hit and leaves a trail of
// matrices behind it. The code is in src/game/AProjectileFreezeRay.cpp.
class AProjectileFreezeRay : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileFreezeRay();
    virtual ~AProjectileFreezeRay();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void SetUp(TUnk7F1820F8Obj *a_pUnk40, TBOOL a_bUnk474);
    TBOOL FindGround(const TVector4 &a_rUnk10, TVector4 &a_rOut, TVector4 &a_rNormal);

    TUnk7F1820F8Obj *m_pShooter;     // 0x40
    TUINT8 m_aUnk44[0xC];          // 0x44..0x4F
    TVector4 m_vUnk50;             // 0x50
    TFLOAT m_fTraceTime;               // 0x60: time to the first trace
    TFLOAT m_fTrailTime;               // 0x64: time to the next trail matrix
    AParticleEmitter *m_pTrail;     // 0x68: the trail effect
    TINT m_iTrailToggle;                 // 0x6C: toggled after every trail
    TMatrix44 m_aTrailMatrices[16];       // 0x70: the trail matrices
    TINT m_iNextMatrix;                // 0x470: the next matrix to write
    TINT m_iHit;                // 0x474: hit flag
    TINT m_iHitFreezable;                // 0x478: set by the query callback when it hits an entity that slot 0x1C0 accepts
    TUINT8 m_aUnk47C[4];           // 0x47C..0x47F, alignment padding
};


// The collision-query callback (defined after AProjectileFreezeRay: ProDG
// writes the vtables in the reverse order of class definition, and the
// original has this one first). Slots 1-4, 6 and 7 come from main's
// ACollisionFunctor; slot 5 and the destructor (slot 8) are this unit's. All
// its virtual functions are inline: the trace helper inlines the
// destructor, and ProDG writes the vtable and both functions as local
// copies after the static initialiser, as in the original. The data
// follows the inherited vtable pointer at +4, so ProDG keeps that pointer
// at 0.
class AFreezeRayFunctor : public ACollisionFunctor {
public:
    inline virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit);
    virtual ~AFreezeRayFunctor() {}

    AProjectileFreezeRay *m_pOwner; // 0x4: the projectile that owns the query
};



#endif
