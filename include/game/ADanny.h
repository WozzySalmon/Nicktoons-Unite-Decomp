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

class AAIBehaviour;
class AAnimatableObject;
class AAnimationEvent;
class AAnimationBreakpoint;

// Danny's player entity (0x590 bytes, alignment 16), parent APlayerEntity.
// Its primary vtable is _vt.6ADanny and its TObject vtable _vt.6ADanny.7TObject;
// the overrides below are the slots that differ from APlayerEntity's
// (tools/vtdiff.py). The code is in src/game/ADanny.cpp.
class ADanny : public APlayerEntity {
    TDECLARE_CLASS();

public:
    ADanny();
    virtual ~ADanny();

    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual TINT GetState(); // slot 24
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual TFLOAT GetEyeHeight(); // slot 36
    virtual void OnDeath(); // slot 46
    virtual void UpdateAttachments(); // slot 55
    virtual void StopActions(void *, TINT, const TVector4 *); // slot 68
    virtual TINT GetTouchAttack(TINT a_iUnk); // slot 93
    virtual TINT IsAttacking(); // slot 94
    virtual TBOOL SetWeapon(TINT a_iState); // slot 95
    virtual TFLOAT GetFollowerSize(); // slot 110
        virtual void UpdateJumpStates(TFLOAT a_fDeltaTime); // slot 131
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual void SetHumanControlled(TINT a_iControlled = 0); // slot 145
    virtual void OnActionButton(TINT a_iReleased); // slot 148
    virtual void UpdateAttackButton(TINT); // slot 149
    virtual TINT OnShieldButton(TINT a_iOn, TINT a_iRetry); // slot 150
    virtual void OnCommandButton(TINT a_iReleased); // slot 151
    virtual TBOOL CanSwitchWeapon(); // slot 155
    virtual void OnJumpPressed(); // slot 156
    virtual void OnJumpButton(TINT a_iReleased); // slot 157
    virtual TFLOAT GetEffectHeight(); // slot 158
    virtual void OnKilledEnemy(); // slot 159
    virtual void Attack(TINT); // slot 162
    virtual TBOOL CanAttack(TINT); // slot 163
    virtual void PlayChargeAnimation(); // slot 167
    virtual void UpdateAttackState(); // slot 171
    virtual TBOOL CanCharge(); // slot 175: ADanny::CanCharge (inline: after the static initialiser)
    virtual void StopAttack(); // slot 176
    virtual void PlaySpecialSound(); // slot 188
    virtual TBOOL CanUseSpecial(); // slot 192
    virtual void UseSpecial(TINT); // slot 193
    virtual const TCHAR *GetCharacterName(); // slot 195
    virtual TINT GetNumIdleAnimations(); // slot 196
    virtual TINT PlayIdleAnimation(TINT); // slot 197
    virtual TINT PlaysPhaseSound(); // slot 198: ADanny::PlaysPhaseSound (inline: after the static initialiser)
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

    // Helper functions of this unit.
    void OnFistCharged();
    TINT CanGhostWail();
    void StopGhostWail();
    TINT TrySetPhased(TINT a_iMode);
    TINT CanPossess();
    TINT TryPossess(void *a_pUnk);
};

inline TBOOL ADanny::CanCharge() { return APlayerEntity::CanCharge(); }
inline TINT ADanny::PlaysPhaseSound() { return m_iPlaysPhaseSound; }

#endif
