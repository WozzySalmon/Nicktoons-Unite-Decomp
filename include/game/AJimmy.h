#ifndef GAME_AJIMMY_H
#define GAME_AJIMMY_H

#include "game/APlayerEntity.h"

class AAIBehaviour;
class AAnimatableObject;
class AAnimationEvent;
class AWeaponAirBlaster;
class AWeaponFlareGun;
class AWeaponShrinkGun;
class AWeaponQuarterBackGear;
class AAnimationBreakpoint;
class ASSeq;

// Jimmy's player entity (0x570 bytes), in game/AJimmy.cpp. Its main vtable is
// _vt.6AJimmy (APlayerEntity's with the overrides below) and its TObject
// vtable _vt.6AJimmy.7TObject. The overrides keep the names and argument
// types of the slots in the parent headers (tools/vtdiff.py _vt.6AJimmy
// lbl_80058B28).
// m_iUnk174 is the weapon in hand: 0 the air blaster, 1 the shrink gun, 2
// the quarter-back gear, 3 the flare gun.
class AJimmy : public APlayerEntity {
    TDECLARE_CLASS();

public:
    AJimmy();
    virtual ~AJimmy(); // slot 1

    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetVisible(TINT a_iVisible); // slot 18
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual TFLOAT GetEyeHeight(); // slot 36
    virtual void OnDeath(); // slot 46
    virtual void UpdateAttachments(); // slot 55
    virtual void StopActions(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 68
    virtual TINT GetTouchAttack(TINT a_iState); // slot 93
    virtual TBOOL SetWeapon(TINT a_iState); // slot 95
    virtual TBOOL IsKnockedBack(); // slot 106
    virtual TBOOL AttackDrawsHelp(); // slot 116
    virtual void GetTurnSettings(TINT a_iState, TVector4 &a_rOut); // slot 126
    virtual TFLOAT GetTurnTolerance(); // slot 127
    virtual void CheckLanding(); // slot 130
    virtual void UpdateJumpStates(TFLOAT a_fDeltaTime); // slot 131
    virtual void UpdateScale(TFLOAT a_fDeltaTime); // slot 132
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual void UpdateAttackButton(TINT a_iReleased = 0); // slot 149
    virtual TBOOL CanSwitchWeapon(); // slot 155
    virtual TFLOAT GetEffectHeight(); // slot 158
    virtual void OnKilledEnemy(); // slot 159
    virtual TBOOL CanSwapPlayer(); // slot 160
    virtual void Attack(TINT a_iCharged); // slot 162
    virtual TBOOL CanAttack(TINT a_iTarget); // slot 163
    virtual void PickTarget(TINT a_iCharged); // slot 165
    virtual void PlayChargeAnimation(); // slot 167
    virtual void SetWeaponVisible(TINT a_iVisible); // slot 168
    virtual void UpdateAttackState(); // slot 171
    virtual TINT IgnoresTarget(ANTWorldEntity *a_pOther); // slot 172
    virtual TBOOL CanCharge(); // slot 175
    virtual void StopAttack(); // slot 176
    virtual void PlaySpecialSound(); // slot 188
    virtual TBOOL CanUseSpecial(); // slot 192
    virtual void UseSpecial(TINT a_iReleased); // slot 193
    virtual const TCHAR *GetCharacterName(); // slot 195
    virtual TINT GetNumIdleAnimations(); // slot 196
    virtual TINT PlayIdleAnimation(TINT a_iIdle); // slot 197
    // Slot 199, Jimmy's own: AWeaponManager::IsUnlocked for weapon 9 (slot
    // 192 tests it).
    virtual TINT HasQuarterBackGear(); // slot 199

    // Ends the quarter-back gear's charge (a_iUnk 1: also resets the gear).
    void EndGearCharge(TINT a_iUnk);
    void UpdateWeaponAttachments();
    void PlayBlasterAnimation(TINT a_iState, TFLOAT a_fTime);
    // Stops the air blaster's moves.
    void StopBlasterAnimations();
    void PlayFlareGunAnimation(TINT a_iState, TFLOAT a_fTime);
    // Stops the flare gun's moves.
    void StopFlareGunAnimations();
    void StartGear(); // the gear's PlayWearAnimation(1)
    // The weapon in hand's animation for the state a_iState.
    void PlayWeaponAnimation(TINT a_iState, TFLOAT a_fTime);
    void StopWeaponAnimations();
    // The weapon in hand is charged.
    void OnWeaponCharged();
    // The shrink gun's overload: called by AWeaponShrinkGun (through
    // ANTCharEntity's declaration).
    void EndShrinkGun();

    TINT m_iHandBone;                    // 0x540: bone "ch_r_locator"
    TINT m_iHeadBone;                    // 0x544: bone "c_head"
    // Jimmy's weapons (the destructor deletes them).
    AWeaponAirBlaster *m_pAirBlaster;      // 0x548
    AWeaponFlareGun *m_pFlareGun;        // 0x54C
    AWeaponShrinkGun *m_pShrinkGun;       // 0x550
    AWeaponQuarterBackGear *m_pQuarterBackGear; // 0x554
    TINT m_iNextWeapon;                    // 0x558
    TFLOAT m_fOverchargeTime;                  // 0x55C
    TINT m_iDashStarted;                    // 0x560
    TFLOAT m_fShrinkGunTime;                  // 0x564
    TUINT8 m_aUnk568[0x570 - 0x568];   // 0x568..0x56F
};

#endif
