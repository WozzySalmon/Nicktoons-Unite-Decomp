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

    virtual void Unk03(TFLOAT a_fDeltaTime);
    virtual void Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Unk06();
    virtual void Unk07();

    void Unk7F186EC4(TUnk7F16D5C4 *a_pOwner, TINT a_iType);
    // The -1.0f after Unk03's constants in .rodata: a function the original
    // linker removed (other projectiles have the same one).
    TSTRIPPED TFLOAT StrippedNegOne();

    TFLOAT m_fUnk40;             // 0x40: counts up to 1 in Unk03
    TUnk7F16D5C4 *m_pUnk44;      // 0x44: the owner passed to Unk7F186EC4
    AParticleSystemGeneric *m_pUnk48;      // 0x48: the second effect
    AParticleSystemGeneric *m_pUnk4C;   // 0x4C: the first effect
    AParticle *m_pUnk50;         // 0x50: the particle the second effect emits
    TINT m_iUnk54;               // 0x54: the type passed to Unk7F186EC4
    TUINT8 m_aUnk58[0x8];        // 0x58..0x5F: padding to 0x60
};

#endif
