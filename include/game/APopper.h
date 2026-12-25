#ifndef GAME_APOPPER_H
#define GAME_APOPPER_H

#include "game/AEnemy.h"

class AAIBehaviour;
class AAnimatableObject;
class AAnimationBreakpoint;
class AAnimationEvent;
class AShieldPopper;
class TPString8;
class TVector4;

// APopper (0x420 bytes), parent AEnemy. Its main vtable is _vt.7APopper,
// its TObject vtable _vt.7APopper.7TObject and its ATriggerUtil table _vt.7APopper.12ATriggerUtil.
// The code is in src/game/APopper.cpp.
class APopper : public AEnemy {
    TDECLARE_CLASS();

public:
    APopper();
    virtual ~APopper(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnDeath(); // slot 46
    virtual TINT CanBeFrozen(); // slot 56
    virtual void StartKnockback(TINT a_iKind, const TVector4 *a_pDirection); // slot 98
    virtual void LaunchKnockback(TINT a_iType); // slot 103
    virtual TINT CanBeControlled(); // slot 111
    virtual void PossessedAttack(); // slot 113
    virtual void PossessedChargeAttack(TINT a_iReleased); // slot 114
    virtual TFLOAT GetChargeTime(); // slot 115
    virtual void PlayStateAnimation(TINT a_iState);
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual void JumpAwayFrom(const TVector4 &a_rcFrom); // slot 159

    TFLOAT m_fFacingAngle;         // 0x400: facing angle
    TFLOAT m_fShotTime;         // 0x404: time until the next shot
    TINT m_aiGunBones[4];        // 0x408: the four gun bones
    TINT m_iCentreGunBone;           // 0x418: the centre gun bone
    AShieldPopper *m_pPopperShield; // 0x41C

private:
    void FindGunBones();
    void UpdateTurnAnimation();
};

#endif
