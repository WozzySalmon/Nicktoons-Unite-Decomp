#ifndef GAME_AWEAPONGHOSTFIST_H
#define GAME_AWEAPONGHOSTFIST_H

#include "game/AApplication.h"
#include "game/AWeapon.h"
#include "game/AGameplayData.h"
#include "game/AProjectileGhostFist.h"
#include "game/AProjectileManager.h"
#include "game/AWeaponManager.h"
#include "game/ATwinParticleEffect.h"
#include "toshi/TVector4.h"
#include "toshi/TMathFunctions.h"

class TVector4;

// A ghost enemy's fist (0x60 bytes). Its class is registered as a runtime
// class, with TObject as TClass's parent, but the constructor calls AWeapon's:
// its vtable has AWeapon's twelve entries plus one. No Toshi decomp has this
// class. The code is in src/game/AWeaponGhostFist.cpp.
class AWeaponGhostFist : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponGhostFist();
    virtual ~AWeaponGhostFist();

    virtual TINT GetWeaponType(); // returns 0
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void StopCharge();

    // The extra vtable slot; creates the hit and updates the weapon.
    virtual void FireFist(const TVector4 &a_rVec);

    void StartFistEffects(const TVector4 &a_rVec, const TVector4 &a_rVec1);
    void MoveFistEffects(const TVector4 &a_rVec, const TVector4 &a_rVec1);
    void MoveFistEffectsFrom(const TVector4 &a_rVec, const TVector4 &a_rVec1, const TVector4 &a_rVec2);
    void SetCollisionMask(TINT a_iCollisionMask);
    void SetStrike(TINT a_iStrikeKind);

    ATwinParticleEffect m_oLeftFistEffect;
    ATwinParticleEffect m_oRightFistEffect;
    TFLOAT m_fChargeTime; // -1.0f
    TINT m_iStrike;
    TUINT8 m_aUnk38[8];
    TVector4 m_vFistPosition;
    TINT m_iCollisionMask; // 0xC1, or 0x10
    AProjectileGhostFist *m_pHit; // 0x54, from AProjectileManager::Fire
    TINT m_iStrikeKind;
    TUINT8 m_aUnk5C[4];
};

// Free function in other units.
extern const TFLOAT g_fPi;
extern const TFLOAT g_fHalfPi;
extern const TFLOAT g_fTwoPi;

#endif
