#ifndef GAME_AWEAPONGHOSTFIST_H
#define GAME_AWEAPONGHOSTFIST_H

#include "game/AApplication.h"
#include "game/AWeapon.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AProjectileGhostFist.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk7F1E52B8.h"
#include "toshi/TVector4.h"

class TVector4;

// The part of the entity at +0x9C that the fist asks for a damage value.
// Its vtable slot at 0x5C is the eleventh virtual function, as in
// AWaterMesh::Unk10. The class is not decompiled, so the slots are named
// after their offsets.
class TUnk7F193680PartBase {
public:
    virtual void Unk0() = 0;
    virtual void Unk1() = 0;
    virtual void Unk2() = 0;
};

class TUnk7F193680Part : public TUnk7F193680PartBase {
public:
    virtual void Unk3() = 0;
    virtual void Unk4() = 0;
    virtual void Unk5() = 0;
    virtual void Unk6() = 0;
    virtual void Unk7() = 0;
    virtual void Unk8() = 0;
    virtual void Unk9() = 0;
    virtual TFLOAT Unk5C() = 0;
};

// A ghost enemy's fist (0x60 bytes). Its class is registered as a runtime
// class, with TObject as TClass's parent, but the constructor calls
// AWeapon's: its vtable has AWeapon's twelve entries plus one. No Toshi
// decomp has this class, so its own functions keep their addresses' names.
// The code is in src/game/AWeaponGhostFist.cpp.
class AWeaponGhostFist : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponGhostFist(); // fn_7F1933B4
    virtual ~AWeaponGhostFist();

    virtual TINT Unk7F18BA04() __asm__("fn_7F193C3C"); // returns 0
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime) __asm__("fn_7F19347C");
    virtual void Unk7F18BA1C() __asm__("fn_7F193530");

    // The extra vtable slot; creates the hit and updates the weapon.
    virtual void Unk7F193680(const TVector4 &a_rVec) __asm__("fn_7F193680");

    void Unk7F1934CC(const TVector4 &a_rVec, const TVector4 &a_rVec1) __asm__("fn_7F1934CC");
    void Unk7F19358C(const TVector4 &a_rVec, const TVector4 &a_rVec1) __asm__("fn_7F19358C");
    void Unk7F1935F0(const TVector4 &a_rVec, const TVector4 &a_rVec1, const TVector4 &a_rVec2) __asm__("fn_7F1935F0");
    void Unk7F193B7C(TINT a_iUnk) __asm__("fn_7F193B7C");
    void Unk7F193B9C(TINT a_iUnk) __asm__("fn_7F193B9C");

    TUnk7F1E52B8 m_unk10;
    TUnk7F1E52B8 m_unk20;
    TFLOAT m_fUnk30; // -1.0f
    TINT m_iUnk34;
    TUINT8 m_aUnk38[8];
    TVector4 m_vec40;
    TINT m_iUnk50; // 0xC1, or 0x10
    AProjectileGhostFist *m_pHit; // 0x54, from TUnk80195C20::Unk7F16D5C4
    TINT m_iUnk58;
    TUINT8 m_aUnk5C[4];
};

// Free function in a unit that is still the original's code.
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");
// fn_7F312390 also reads a second float (r4): ADeathZone's fn_7F15F584
// passes the doubled time step there.
TFLOAT Unk7F312390(TFLOAT a_fValue, TFLOAT a_fUnk) __asm__("fn_7F312390");
extern TFLOAT lbl_80197438;
extern TINT lbl_8019743C;
extern TFLOAT lbl_80197440;
extern TINT lbl_80197444;
extern TFLOAT lbl_80197448;
extern TINT lbl_8019744C;
extern TFLOAT lbl_80197450;
extern TINT lbl_80197454;
extern const TFLOAT lbl_801984C8;
extern const TFLOAT lbl_801984CC;
extern const TFLOAT lbl_801984D0;

#endif
