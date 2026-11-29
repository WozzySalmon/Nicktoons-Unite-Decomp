#ifndef GAME_TUNK80195C20_H
#define GAME_TUNK80195C20_H

// Placeholder for the projectile manager (its own unit is still the
// original's code, so its other functions keep their addresses' names).
// AProjectile's Unk06 hands completed projectiles back to it.

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class AProjectile;

// The object fn_7F16D5C4 allocates (fn_7F16D7CC) and fills in.
class TUnk7F16D7CC {
public:
    TUINT8 m_aUnk00[0x40]; // 0x0
    void *m_pUnk40;        // 0x40
    TUINT8 m_aUnk44[0x18]; // 0x44
    TFLOAT m_fUnk5C;       // 0x5C: ADripEmitter's random drip scale
    TUINT8 m_aUnk60[0x24]; // 0x60
    TINT m_iUnk84;         // 0x84
    TUINT8 m_aUnk88[0x28]; // 0x88
    void *m_pUnkB0;        // 0xB0
    TBOOL m_bUnkB4;        // 0xB4
    TUINT8 m_aUnkB8[0x8];  // 0xB8
    TVector4 m_vUnkC0;     // 0xC0
    TUINT8 m_aUnkD0[0x14]; // 0xD0..0xE3, AWeaponGhostFist's hit parameters
    TFLOAT m_fUnkE4;       // 0xE4

    // Functions in this unit are still the original's code; only the ones
    // AWeaponGhostFist calls are declared, with their addresses' names.
    void Unk7F1842F0(void *a_pEntity, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F1842F0");
    void Unk7F184C44(TINT a_iUnk) __asm__("fn_7F184C44");
    void Unk7F184C4C(TFLOAT a_fValue) __asm__("fn_7F184C4C");
    void Unk7F184C70(const TVector4 *a_pVec) __asm__("fn_7F184C70");
    void Unk7F184CD4(TFLOAT a_fValue1, TFLOAT a_fValue2) __asm__("fn_7F184CD4");
    void Unk7F184CE4(TFLOAT a_fValue) __asm__("fn_7F184CE4");
    // Set up a drip projectile from the emitter's type and drop parameters.
    void Unk7F17F828(TINT a_iUnk, void *a_pUnk, TFLOAT a_fGravity,
                     TFLOAT a_fFriction, TINT a_iType) __asm__("fn_7F17F828");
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
