#ifndef GAME_APROJECTILEGHOSTWAIL_H
#define GAME_APROJECTILEGHOSTWAIL_H

#include "game/AProjectile.h"
#include "game/AModelInstance.h"
#include "game/AKeyframedValue.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"

class ANTWorldEntity;

// The ghost's wail projectile (0xA0 bytes, 16-aligned; the name comes from
// the class-name string in the unit). It carries a counted model instance,
// an owner entity, a keyframed value driving the effect and four parameters.
// The code is in src/game/AProjectileGhostWail.cpp.
class AProjectileGhostWail : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileGhostWail();
    virtual ~AProjectileGhostWail();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    // f1 is passed by the callers but this function never reads it.
    void SetUp(TFLOAT a_fUnused, ANTWorldEntity *a_pShooter, TFLOAT a_f94,
                     TMatrix44 &a_rMatrix, TFLOAT a_f90, TFLOAT a_fUnk1, TFLOAT a_fTime1,
                     TFLOAT a_fUnk2, TFLOAT a_fTime2, TFLOAT a_f98, TINT a_iKind);

    TRef<AModelInstance> m_pModel; // 0x40: counted "fx_ghostwail" model
    ANTWorldEntity *m_pShooter;  // 0x44: the entity that fired it
    AKeyframedValue m_oOpacity;     // 0x48: keyframed effect value
    TFLOAT m_fScale;           // 0x8C
    TFLOAT m_fScaleSpeed;           // 0x90
    TFLOAT m_fScaleDrag;           // 0x94
    TFLOAT m_fUnk98;           // 0x98
    TINT m_iKind;             // 0x9C

    // Stand-in for a removed inline member: its -1.0f stays in this unit's
    // .rodata; the TSTRIPPED code is dropped by the build.
    TFLOAT UnkStripped() TSTRIPPED;
};

#endif
