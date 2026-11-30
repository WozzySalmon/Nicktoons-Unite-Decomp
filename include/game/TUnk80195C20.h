#ifndef GAME_TUNK80195C20_H
#define GAME_TUNK80195C20_H

// Placeholder for the projectile manager (its own unit is still the
// original's code, so its other functions keep their addresses' names).
// AProjectile's Unk06 hands completed projectiles back to it.

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class AProjectile;

// The object fn_7F16D5C4 allocates (fn_7F16D7CC) and fills in.
class TUnk7F16D7CC {
public:
    TUINT8 m_aUnk00[0x20]; // 0x0
    TINT m_iUnk20;         // 0x20: the collision query's type filter
    TUINT8 m_aUnk24[0x18]; // 0x24..0x3B
    TINT m_iUnk3C;         // 0x3C: the collision query's owner type
    void *m_pUnk40;        // 0x40
    TUINT8 m_aUnk44[0x18]; // 0x44
    TFLOAT m_fUnk5C;       // 0x5C: ADripEmitter's random drip scale
    TUINT8 m_aUnk60[0x4];  // 0x60..0x63
    TFLOAT m_fUnk64;       // 0x64: compared with each entity's translation.y
    TUINT8 m_aUnk68[0x1C]; // 0x68..0x83
    TINT m_iUnk84;         // 0x84
    TUINT8 m_aUnk88[0x28]; // 0x88
    void *m_pUnkB0;        // 0xB0
    TBOOL m_bUnkB4;        // 0xB4
    TUINT8 m_aUnkB8[0x8];  // 0xB8
    TVector4 m_vUnkC0;     // 0xC0
    TUINT8 m_aUnkD0[0x14]; // 0xD0..0xE3, AWeaponGhostFist's hit parameters
    TFLOAT m_fUnkE4;       // 0xE4

    // AWeaponFreezeRay fills in the projectiles it creates with this helper
    // (it takes a flag); the other one is AProjectileFreezeRayCharged's
    // Unk7F183518.
    void Unk7F182934(void *a_pEntity, TINT a_iUnk) __asm__("fn_7F182934");
    // The two functions AWeaponDoodleBob calls on the projectile it gets
    // from Unk7F16D5C4.
    void Unk7F17DAE0(void *a_pEntity) __asm__("fn_7F17DAE0");
    void Unk7F17D9FC() __asm__("fn_7F17D9FC");
};

class TUnk80195C20 {
public:
    void Unk7F16D650(AProjectile *a_pProjectile) __asm__("fn_7F16D650");
    void Unk7F16D41C(TFLOAT a_fDeltaTime) __asm__("fn_7F16D41C");
    TUnk7F16D7CC *Unk7F16D5C4(TINT a_iValue, const TVector4 &a_rPos, const TVector4 &a_rDirection)
        __asm__("fn_7F16D5C4");

    static TUnk80195C20 *ms_pSingleton __asm__("lbl_80195C20");
};

#endif
