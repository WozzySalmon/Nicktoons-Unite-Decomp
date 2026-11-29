#ifndef GAME_AWEAPONWATERSPRAYIMPL_H
#define GAME_AWEAPONWATERSPRAYIMPL_H

// Placeholders for the objects game/AWeaponWaterSpray.cpp uses whose own
// units are still the original's code. Their functions keep their addresses'
// names.

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TNodeList.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"
#include "game/AParticle.h"
#include "game/TUnk80195C20.h"

// The effect the weapon starts (0x7F22CE88 reads its 0x110, 0x7F22CF48
// changes a flag on the object at its 0xC).
class TUnk7F22CE88Obj;

class TUnk7F22CF48Obj {
public:
    void Unk7F22CF48Ex(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F22CF48");
    void Unk7F22CF78() __asm__("fn_7F22CF78");

    TUINT8 m_aUnk0[0x10]; // 0x0..0xF
    TVector4 m_vUnk10;    // 0x10: AProjectilePocketPoofer copies a vector here
    TVector4 m_vUnk20;    // 0x20: AProjectileGhostRageVortex copies its position here
    TVector4 m_vUnk30;       // 0x30: AProjectileFlare's flame direction
    TUINT8 m_aUnk40[0x28];   // 0x40..0x67
    TFLOAT m_fUnk68;         // 0x68: the fleabot-boss bombs read the effect's life here
    TUINT8 m_aUnk6C[0x3C];   // 0x6C..0xA7
    TINT m_iUnkA8;           // 0xA8: count used by AShieldTimmy's slot 83
    TUINT8 m_aUnkAC[0x30];   // 0xAC..0xDB
    TUINT32 m_uUnkDC;     // 0xDC: bit 4 is read by AProjectileGhostFist

    // AShieldVlad's slot 3 reads the object at 0x110 of this effect.
    TUINT8 m_aUnkE0[0x30]; // 0xE0..0x10F
    TUnk7F22CE88Obj *m_pUnk110; // 0x110: the emitter in use (fn_7F22CE88 returns one)
};

class TUnk7F22CF48Holder {
public:
    TUnk7F22CF48Obj *m_pUnk0; // 0x0
    TUnk7F22CF48Obj *m_pUnk4; // 0x4
    TUINT8 m_aUnk8[0x80];     // 0x8..0x87
    TINT m_iUnk88;            // 0x88
    TUINT8 m_aUnk8C[0x4];     // 0x8C
    TVector4 m_vUnk90;        // 0x90: the model's first matrix row
};

class TUnk7F22CE88Obj {
public:
    TUnk7F22CE88Obj *Unk7F22CE88Ex(const class TPString8 &a_rName) __asm__("fn_7F22CE88");
    // The effect's particle (AProjectileRemedy, ACrystalCentre).
    class AParticle *Unk7F233D80() __asm__("fn_7F233D80");
    TBOOL Unk7F233E20() __asm__("fn_7F233E20");
    void Unk7F233DBC(TINT a_iCount) __asm__("fn_7F233DBC");
    void Unk7F233FCC() __asm__("fn_7F233FCC");

    TUINT8 m_aUnk0[0xC]; // 0x0
    TUnk7F22CF48Holder *m_pUnkC; // 0xC
    TNodeList<AParticle> m_oParticleList; // 0x10: the effect's particles
};

// Fills in the projectile made by TUnk80195C20::Unk7F16D5C4 (a free function
// in game/Unk7F18A464.cpp). Its last two arguments are a vector and the
// value of lbl_8008E5B4, which its code reads.
void Unk7F18AB18(TUnk7F16D7CC *a_pProjectile, void *a_pUnk, void *a_pEntity, TINT a_iType,
                 TINT a_iUnk, const TVector4 *a_pVector, TFLOAT a_fUnk) __asm__("fn_7F18AB18");

// The floor-like helper in game/Unk7F28F5D8.cpp.
TINT Unk7F28FD88(TFLOAT a_fValue) __asm__("fn_7F28FD88");

// The 16 pooled names in lbl_800B8230 (the weapons' names).
extern const TCHAR *lbl_800B8230[16];

#endif
