#ifndef GAME_AWEAPONQUARTERBACKGEAR_H
#define GAME_AWEAPONQUARTERBACKGEAR_H

#include "game/AWeapon.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

class APlayerEntity;
class AJimmy;

// Jimmy's quarterback gear (0x4C bytes), in game/AWeaponQuarterBackGear.cpp.
// The two counted models are the helmet and pads; the two words at 0x34 and
// 0x38 are the spine and head bones of the entity's model. The remaining
// fields keep their offsets because this unit gives them no names.
class AWeaponQuarterBackGear : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponQuarterBackGear();
    virtual ~AWeaponQuarterBackGear();

    TINT GetWeaponType() { return 0xB; }
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void SetOwner(ANTWorldEntity *a_pEntity);
    virtual void StopCharge();
    virtual void SetVisible(TBOOL a_bVisible);

    void StartDash(const TVector4 &a_rDirection, TBOOL a_bUnk);
    void StartRun();
    void ResetGear();
    void StopRun();
    void TryDashAtTarget();
    void SetEquipped(TINT a_iEquipped);
    void PlayWearAnimation(TINT a_iUnk);
    void UpdateHelmet();
    void UpdateDashDust(TFLOAT a_fDeltaTime);
    TBOOL HasEnergyLeft();
    void LockMotor();

    TFLOAT m_fUnk10;             // 0x10
    TBOOL m_bRunning;              // 0x14
    TFLOAT m_fRunTime;             // 0x18
    TBOOL m_bDashing;              // 0x1C
    TFLOAT m_fDashTime;             // 0x20
    TINT m_iEquipped;               // 0x24
    TFLOAT m_fDashEnergyTime;             // 0x28
    TFLOAT m_fSavedSpeed;             // 0x2C: the entity's speed before the attack
    TRef<AModelInstance> m_pHelmet; // 0x30: counted helmet model
    TINT m_iHeadBone;               // 0x34: c_head bone
    TINT m_iSpineBone;               // 0x38: c_spine1 bone
    TUINT8 m_aUnk3C[8];          // 0x3C..0x43
    TFLOAT m_fDustTime;             // 0x44
    TFLOAT m_fEnergyOwed;             // 0x48
};

#endif
