#ifndef GAME_APHASESOLDIER_H
#define GAME_APHASESOLDIER_H

#include "game/AEnemy.h"
#include "game/APhaseSoldierSummon.h"

class AAIBehaviour;
class AAnimatableObject;
class AAnimationBreakpoint;
class AAnimationBreakpointFrame;
class APhaseSoldierBehaviour;
class APhaseSoldierSummon;

// The phase soldier (0x620 bytes), an AEnemy with locator bones and a
// summon helper. Its code is in src/game/APhaseSoldier.cpp.
class APhaseSoldier : public AEnemy {
    TDECLARE_CLASS();

public:
    APhaseSoldier();
    virtual ~APhaseSoldier(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnDeath(); // slot 46
    virtual void UpdateAttachments(); // slot 55
    virtual TINT CanBeFrozen(); // slot 56
    virtual TINT GetPhasedOut(); // slot 85
    virtual TINT GetEnemyType(); // slot 145
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual void PutInPoofer(); // slot 167

    // Written out of line after the static initialiser.
    virtual TBOOL CanBeKnockedDown(); // slot 104
    virtual TBOOL CanBeLaunched(); // slot 105
    virtual void StartHitCooldown(); // slot 121

    // Non-virtual helpers (all before the static initialiser).
    APhaseSoldierBehaviour *GetSoldierBehaviour();
    void StartSummon();
    void CancelSummon();
    TBOOL CanSummon();
    void SetIdleMode(TINT a_iState);
    static void UpdateAttachmentsCallback(void *a_pArg);

    TINT m_iRightHandBone;                // 0x400: locator bone name
    TINT m_iLeftHandBone;                // 0x404
    TINT m_iIdleMode;                // 0x408: 0, 1 or 3
    TINT m_iAttackHit;                // 0x40C
    APhaseSoldierSummon m_oSummon; // 0x410..0x5FF
    TINT m_iTargetCount600;        // 0x600
    TINT m_aiTargets604[4];        // 0x604..0x613
    TUINT8 m_aUnk614[0xC];         // 0x614..0x61F
};

#endif
