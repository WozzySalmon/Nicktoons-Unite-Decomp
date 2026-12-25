#ifndef GAME_ATIMMY_H
#define GAME_ATIMMY_H

#include "game/APlayerEntity.h"
#include "game/AWeapon.h"
#include "game/AWeaponFreezeRay.h"
#include "game/AWeaponStarFlinger.h"
#include "game/AShield.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AWeaponRemedy.h"
#include "game/AWeaponCleftBoyWonder.h"
#include "game/AMissileEffect.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

class AAIBehaviour;
class ANTWorldEntity;
class AAnimatableObject;
class AAnimationEvent;
class AModelInstance;
class AAnimationBreakpoint;
class AEntityParams;
class APropValve;

// Timmy's player entity (0x5B0 bytes). Its main vtable is _vt.6ATimmy (renamed
// to this class's vtable) and its TObject vtable _vt.6ATimmy.7TObject. The overrides
// keep the names and argument types of the slots in the parent headers
// (tools/vtdecl.py against lbl_80058B28).
class ATimmy : public APlayerEntity {
    TDECLARE_CLASS();

public:
    ATimmy();
    virtual ~ATimmy(); // slot 1

    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetVisible(TINT a_iVisible); // slot 18
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual TFLOAT GetEyeHeight(); // slot 36
    virtual void OnDeath(); // slot 46
    virtual void UpdateAttachments(); // slot 55
    virtual void StopActions(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 68
    virtual TINT GetTouchAttack(TINT a_iState = 0); // slot 93
    virtual TBOOL SetWeapon(TINT a_iState); // slot 95
    virtual void UpdateJumpStates(TFLOAT a_fDeltaTime); // slot 131
    virtual void UpdateScale(TFLOAT a_fDeltaTime); // slot 132
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual void SetHumanControlled(TINT a_iControlled = 0); // slot 145
    virtual void UpdateAttackButton(TINT a_iReleased = 0); // slot 149
    virtual TBOOL CanSwitchWeapon(); // slot 155
    virtual TFLOAT GetEffectHeight(); // slot 158
    virtual void OnKilledEnemy(); // slot 159
    virtual TBOOL CanSwapPlayer(); // slot 160
    virtual void Attack(TINT a_iCharged); // slot 162
    virtual TBOOL CanAttack(TINT); // slot 163
    virtual TINT UseTarget(ANTWorldEntity *a_pValve); // slot 164
    virtual void PlayChargeAnimation(); // slot 167
    virtual void SetWeaponVisible(TINT); // slot 168
    virtual void UpdateAttackState(); // slot 171
    virtual void StopAttack(); // slot 176
    virtual void PlaySpecialSound(); // slot 188
    virtual TBOOL CanUseSpecial(); // slot 192
    virtual void UseSpecial(TINT a_iReleased); // slot 193
    virtual AWeapon * GetCurrentWeapon(); // slot 194
    virtual const TCHAR *GetCharacterName(); // slot 195
    virtual TINT GetNumIdleAnimations(); // slot 196
    virtual TINT PlayIdleAnimation(TINT a_iIdle); // slot 197

    // Non-virtual functions of this unit.
    void OnWeaponCharged();
    TINT IsAtFullSpeed();
    void StartRemedy();
    void EndRemedy();
    TBOOL CanUseRemedy();

    TINT m_iUnk540;                 // 0x540
    TINT m_iHandBone;                 // 0x544: bone "c_r_locator"
    TINT m_iForearmBone;                 // 0x548: bone "c_r_forearm"
    TINT m_iUnk54C;                 // 0x54C
    TINT m_iCharged;                 // 0x550
    AWeaponStarFlinger *m_pWeapon554; // 0x554
    AWeaponCleftBoyWonder *m_pWeapon558; // 0x558
    AWeaponFreezeRay *m_pWeapon55C; // 0x55C
    AWeaponRemedy *m_pRemedy560;    // 0x560
    ATimmyWeapon *m_pActiveWeapon;       // 0x564
    TINT m_iChargeState;                 // 0x568
    TINT m_iComboStep;                 // 0x56C
    TFLOAT m_fComboTime;               // 0x570
    TFLOAT m_fRemedyTime;               // 0x574
    TINT m_iTurningValve;                 // 0x578
    ANTWorldEntity *m_pValve;                // 0x57C: the valve being used
    TVector4 m_vValveTarget;             // 0x580..0x58F
    TINT m_iBone590;                // 0x590: bone "ch_r_locator"
    TINT m_iShownModel;                 // 0x594: index into m_apModel598
    TRef<AModelInstance> m_aModel598[2]; // 0x598, 0x59C, counted
    TINT m_iWeaponBeforeRemedy;                 // 0x5A0
    TUINT8 m_aUnk5A4[0xC];          // 0x5A4..0x5AF (size 0x5B0)
};

#endif
