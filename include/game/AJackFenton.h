#ifndef GAME_AJACKFENTON_H
#define GAME_AJACKFENTON_H

#include "game/AEnemy.h"
#include "game/AModelInstance.h"
#include "game/ALinearPair.h"
#include "toshi/TRef.h"

class AAnimatableObject;
class AAnimationEvent;
class AAIBehaviour;
class AAnimationBreakpoint;
class AAIPathFinder;
class TPString8;
class TVector4;

// Jack Fenton (0x450 bytes), an enemy with two glove models whose bones are
// driven by two animated values. Its main vtable is lbl_8006C458 (AEnemy's
// 178 slots with the overrides below), its ATriggerUtil table lbl_8006C438
// and its TObject table lbl_8006C9F8. The code is in src/game/AJackFenton.cpp.
class AJackFenton : public AEnemy {
    TDECLARE_CLASS();

public:
    AJackFenton();
    virtual ~AJackFenton(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetVisible(TINT a_iVisible); // slot 18
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual TINT CanBeShrunk(); // slot 40
    virtual void OnDeath(); // slot 46
    virtual TBOOL IsPlayerControlled(); // slot 81
    virtual TINT IsAttacking(); // slot 94
    virtual void StartKnockback1(); // slot 99
    virtual TBOOL CanBeKnockedDown(); // slot 104
    virtual TBOOL CanBeLaunched(); // slot 105
    virtual void PossessedAttack(); // slot 113
    virtual void PossessedChargeAttack(TINT a_iReleased); // slot 114
    virtual TFLOAT GetChargeTime(); // slot 115
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual void SetFrozen(TINT a_iFrozen); // slot 156
    virtual TINT IsKnockedDown(); // slot 158
    virtual void JumpAwayFrom(const TVector4 &a_rcFrom); // slot 159

    TINT m_iGloveState; // 0x400: the glove state
    TRef<AModelInstance> m_aGloves[2]; // 0x404: the left and right gloves
    TFLOAT m_afGloveTimes[2]; // 0x40C: how long each glove has been out (see Tick)
    TINT m_iLeftGloveBone; // 0x414: the left glove's hand bone
    TINT m_iRightGloveBone; // 0x418: the right glove's hand bone
    ALinearPair m_oGloveScroll1; // 0x41C
    ALinearPair m_oGloveScroll2; // 0x430
    TUINT8 m_aUnk444[0xC]; // 0x444..0x44F
};

#endif
