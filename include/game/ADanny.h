#ifndef GAME_ADANNY_H
#define GAME_ADANNY_H

#include "game/APlayerEntity.h"
#include "game/AEntityHash.h"
#include "game/AEnemy.h"
#include "game/AFriendEntity.h"
#include "game/AZombieBase.h"
#include "toshi/TPString8Static.h"

#include "game/AWeaponGhostFist.h"
#include "game/AWeaponPhaseShift.h"
#include "game/AShieldDanny.h"
#include "game/AWeaponGhostWail.h"
#include "game/ADizzyStars.h"
#include "game/AMissileEffect.h"
#include "game/AVoiceData.h"

class AAnimationBreakpoint;

// Danny's player entity (0x590 bytes, alignment 16), parent APlayerEntity.
// Its primary vtable is lbl_80056C90 and its TObject vtable lbl_800572E0;
// the overrides below are the slots that differ from APlayerEntity's
// (tools/vtdiff.py). The code is in src/game/ADanny.cpp.
class ADanny : public APlayerEntity {
    TDECLARE_CLASS();

public:
    ADanny();
    virtual ~ADanny();

    virtual TBOOL SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual TINT GetState(); // slot 24
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual TFLOAT GetEyeHeight(); // slot 36
    virtual void OnDeath(); // slot 46
    virtual void UpdateAttachments(); // slot 55
    virtual void StopActions(TINT, TINT, TINT); // slot 68
    virtual TINT GetTouchAttack(TINT a_iUnk); // slot 93
    virtual TINT IsAttacking(); // slot 94
    virtual TBOOL SetWeapon(TINT a_iState); // slot 95
    virtual TFLOAT GetFollowerSize(); // slot 110
        virtual void UpdateJumpStates(TFLOAT a_fDeltaTime); // slot 131: fn_7F0918A8
    virtual void PlayStateAnimation(TINT a_iUnk = 0); // slot 133: fn_7F094388
    virtual void *CreateBehaviour(); // slot 134: fn_7F090E64
    virtual void CreateSchedule(); // slot 136: fn_7F090ED8
    virtual void OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138: fn_7F0918C8
    virtual void OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140: fn_7F091EFC
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141: fn_7F093218
    virtual void SetHumanControlled(TINT a_iUnk = 0); // slot 145: fn_7F095090
    virtual void OnActionButton(TINT a_iUnk); // slot 148: fn_7F093828
    virtual void UpdateAttackButton(TINT); // slot 149: fn_7F0939C0
    virtual TINT OnShieldButton(TINT a_iOn, TINT a_iRetry); // slot 150: fn_7F093988
    virtual void OnCommandButton(TINT a_iUnk); // slot 151: fn_7F09395C
    virtual TBOOL CanSwitchWeapon(); // slot 155: fn_7F0944A0
    virtual void OnJumpPressed(); // slot 156: fn_7F094514
    virtual void OnJumpButton(TINT a_iUnk); // slot 157: fn_7F094590
    virtual TFLOAT GetEffectHeight(); // slot 158: fn_7F094698
    virtual void OnKilledEnemy(); // slot 159: fn_7F0946A8
    virtual void Attack(TINT); // slot 162: fn_7F092BA4
    virtual TBOOL CanAttack(TINT); // slot 163: fn_7F092B48
    virtual void PlayChargeAnimation(); // slot 167: fn_7F0928AC
    virtual void UpdateAttackState(); // slot 171: fn_7F093588
    virtual TBOOL CanCharge(); // slot 175: fn_7F095700 (inline: after the static initialiser)
    virtual void StopAttack(); // slot 176: fn_7F093724
    virtual void PlaySpecialSound(); // slot 188: fn_7F095100
    virtual TBOOL CanUseSpecial(); // slot 192: fn_7F0947DC
    virtual void UseSpecial(TINT); // slot 193: fn_7F09485C
    virtual const TCHAR *GetCharacterName(); // slot 195: fn_7F095020
    virtual TINT GetNumIdleAnimations(); // slot 196: fn_7F09502C
    virtual TINT PlayIdleAnimation(TINT); // slot 197: fn_7F095034
    virtual TINT PlaysPhaseSound(); // slot 198: fn_7F095720 (inline: after the static initialiser)
    virtual TFLOAT GetRunSpeed(); // slot 199
    virtual TFLOAT GetWalkSpeed(); // slot 200

    TINT m_iUnk540;
    TINT m_iRightHandBone;   // the right-hand locator bone
    TINT m_iLeftHandBone;   // the left-hand locator bone
    TINT m_iOverlayHandBone;   // the right-hand locator bone (overlay)
    TINT m_iHeadBone;   // the head bone
    AWeaponGhostFist *m_pGhostFist;
    AWeaponPhaseShift *m_pPhaseShift;
    AWeaponGhostWail *m_pGhostWail;
    TINT m_iUnk560;
    TINT m_iCharged;
    TINT m_iUnk568;
    TINT m_iChargeState;
    TINT m_iComboStep;
    TFLOAT m_fPhaseHitTime;
    ANTWorldEntity *m_pSpecialTarget; // 0x578: the enemy Danny goes for (UseSpecial)
    TFLOAT m_fSpecialTime;
    TINT m_iPossessAnimationDone;
    AMissileEffect *m_pMissileEffect;
    TINT m_iPlaysPhaseSound;
    TINT m_iUnk58C; // 0x58C: the object is 0x590 bytes (CreateTObject)

    // Helper functions of this unit (their names are their addresses).
    void OnFistCharged();
    TINT CanGhostWail();
    void StopGhostWail();
    TINT TrySetPhased(TINT a_iUnk);
    TINT CanPossess();
    TINT TryPossess(void *a_pUnk);
};

inline TBOOL ADanny::CanCharge() { return APlayerEntity::CanCharge(); }
inline TINT ADanny::PlaysPhaseSound() { return m_iPlaysPhaseSound; }

#endif
