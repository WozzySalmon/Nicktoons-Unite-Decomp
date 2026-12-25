#ifndef GAME_APROJECTILEWATERSPRAY_H
#define GAME_APROJECTILEWATERSPRAY_H

#include "game/AProjectile.h"
#include "game/AParticle.h"
#include "game/ACollisionManager2.h"

// A 0x70-byte, 16-aligned projectile (the class's name comes from the string
// in its unit's static initialiser). It derives from AProjectile (a list node
// at 0, TObject at 8). The code is in src/game/AProjectileWaterSpray.cpp.
class AProjectileWaterSpray : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileWaterSpray();
    virtual ~AProjectileWaterSpray();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void SetUp(AParticle *a_pParticle, void *a_pEntity, TINT a_iType,
                     TINT a_iUnk64, const TVector4 &a_rVec, TFLOAT a_fUnk44);

    ANTWorldEntity *m_pSource; // 0x40: the ignored entity is at +0x20
    TFLOAT m_fUnk44;       // 0x44
    TUINT8 m_aUnk48[8];    // 0x48..0x4F
    TVector4 m_vOwnerVelocity;     // 0x50
    AParticle *m_pParticle;   // 0x60: the particle that is reset on release
    TINT m_iUnk64;         // 0x64
    TUINT8 m_aUnk68[8];    // 0x68..0x6F
};

#endif
