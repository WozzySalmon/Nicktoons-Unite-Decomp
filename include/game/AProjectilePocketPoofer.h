#ifndef GAME_APROJECTILEPOCKETPOOFER_H
#define GAME_APROJECTILEPOCKETPOOFER_H

#include "game/AParticle.h"
#include "game/AProjectile.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/TUnk7F16D5C4.h"

// A 0x60-byte, 16-aligned projectile named by the unit's
// "AProjectilePocketPoofer" string: an AProjectile with a countdown at 0x40
// and three effects at 0x44, 0x4C and 0x50. The code is in
// src/game/AProjectilePocketPoofer.cpp. The virtual functions keep the names
// of AProjectile's slots; the other function is named after its address.
class AProjectilePocketPoofer : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectilePocketPoofer();
    virtual ~AProjectilePocketPoofer();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void SetUp(TUnk7F16D5C4 *a_pOwner, TINT a_iType);
    // The -1.0f after Update's constants in .rodata: a function the original
    // linker removed (other projectiles have the same one).
    TSTRIPPED TFLOAT StrippedNegOne();

    TFLOAT m_fProgress;             // 0x40: counts up to 1 in Update
    TUnk7F16D5C4 *m_pShooter;      // 0x44: the owner passed to SetUp
    AParticleSystemGeneric *m_pEffect2;      // 0x48: the second effect
    AParticleSystemGeneric *m_pEffect1;   // 0x4C: the first effect
    AParticle *m_pParticle;         // 0x50: the particle the second effect emits
    TINT m_iKind;               // 0x54: the type passed to SetUp
    TUINT8 m_aUnk58[0x8];        // 0x58..0x5F: padding to 0x60
};

#endif
