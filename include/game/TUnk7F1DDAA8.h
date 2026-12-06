#ifndef GAME_TUNK7F1DDAA8_H
#define GAME_TUNK7F1DDAA8_H

#include "toshi/Defines.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "game/AWeaponShrinkGunTargets.h"

// One of the five 0x90-byte aiming effects of AWeaponShrinkGun. Its unit is
// still the original's code, so its functions keep their addresses' names.
class TUnk7F1DDAA8 {
public:
    TUnk7F1DDAA8() __asm__("__15TUnk7F1DDAA8Aim");
    void Unk7F1DDD34(TINT a_iFlag) __asm__("_._15TUnk7F1DDAA8Aim");

    void Unk7F1DDB58(const TString8 &a_rName1, const TString8 &a_rName2, void *a_pUnk,
                     TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("Unk7F1DDB58__15TUnk7F1DDAA8AimRC8TString8T1RC9TPString8fff");
    void Unk7F1DE254(const TVector4 &a_rPos, TFLOAT a_fDeltaTime) __asm__("fn_7F1DE254");
    void Unk7F1DE964() __asm__("Unk7F1DE964__15TUnk7F1DDAA8Aim");
    void Unk7F1DDF50(const TVector4 &a_rPos, ANTWorldEntity *a_pTarget) __asm__("fn_7F1DDF50");
    TBOOL IsAiming() const { return m_iUnk6C != 0; }

    TUINT8 m_aUnk00[0x18];  // 0x0
    TUINT8 m_aUnk18[0x14];  // 0x18: two 5-float vectors
    TUINT8 m_aUnk2C[0x14];  // 0x2C
    ANTWorldEntity *m_pUnk40; // 0x40
    TUINT8 m_aUnk44[0x24];  // 0x44..0x67
    TINT m_iUnk68;          // 0x68
    TINT m_iUnk6C;          // 0x6C: non-zero while aiming
    TFLOAT m_fUnk70;        // 0x70
    TUINT8 m_aUnk74[4];     // 0x74
    TFLOAT m_fUnk78;        // 0x78
    TINT m_iUnk7C;          // 0x7C
    TUINT8 m_aUnk80[0x10];  // 0x80..0x8F
}; // 0x90

#endif
