#ifndef GAME_AWEAPONGHOSTFIST_H
#define GAME_AWEAPONGHOSTFIST_H

#include "game/AApplication.h"
#include "game/AWeapon.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AProjectileGhostFist.h"
#include "game/AProjectileManager.h"
#include "game/AWeaponManager.h"
#include "game/ATwinParticleEffect.h"
#include "toshi/TVector4.h"

class TVector4;

// The part of the entity at +0x9C that the fist asks for a damage value.
// Its vtable slot at 0x5C is the eleventh virtual function, as in
// AWaterMesh::Unk10. The class is not decompiled, so the slots are named
// after their offsets.
class AMotorSpeedViewBase {
public:
    virtual void Unk0() = 0;
    virtual void Unk1() = 0;
    virtual void Unk2() = 0;
};

class AMotorSpeedView : public AMotorSpeedViewBase {
public:
    virtual void Unk3() = 0;
    virtual void Unk4() = 0;
    virtual void Unk5() = 0;
    virtual void Unk6() = 0;
    virtual void Unk7() = 0;
    virtual void Unk8() = 0;
    virtual void Unk9() = 0;
    virtual TFLOAT GetCurrentSpeed() = 0;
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

    virtual TINT GetWeaponType(); // returns 0
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void StopCharge();

    // The extra vtable slot; creates the hit and updates the weapon.
    virtual void FireFist(const TVector4 &a_rVec);

    void StartFistEffects(const TVector4 &a_rVec, const TVector4 &a_rVec1);
    void MoveFistEffects(const TVector4 &a_rVec, const TVector4 &a_rVec1);
    void MoveFistEffectsFrom(const TVector4 &a_rVec, const TVector4 &a_rVec1, const TVector4 &a_rVec2);
    void SetCollisionMask(TINT a_iUnk);
    void SetStrike(TINT a_iUnk);

    ATwinParticleEffect m_oLeftFistEffect;
    ATwinParticleEffect m_oRightFistEffect;
    TFLOAT m_fChargeTime; // -1.0f
    TINT m_iStrike;
    TUINT8 m_aUnk38[8];
    TVector4 m_vec40;
    TINT m_iCollisionMask; // 0xC1, or 0x10
    AProjectileGhostFist *m_pHit; // 0x54, from AProjectileManager::Fire
    TINT m_iUnk58;
    TUINT8 m_aUnk5C[4];
};

// Free function in a unit that is still the original's code.
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");
// fn_7F312390 also reads a second float (r4): ADeathZone's fn_7F15F584
// passes the doubled time step there.
TFLOAT Unk7F312390(TFLOAT a_fValue, TFLOAT a_fUnk) __asm__("fn_7F312390");
extern const TFLOAT g_fPi;
extern const TFLOAT g_fHalfPi;
extern const TFLOAT g_fTwoPi;

#endif
