#ifndef GAME_APLAYERBEHAVIOUR_H
#define GAME_APLAYERBEHAVIOUR_H

#include "game/AAIBehaviour.h"
class ANTWorldEntity;
class APlayerEntity;
class ANTCharEntity;
#include "game/AAIEnemyNode.h"
#include "game/ATeleportSearch.h"

class AGhostTuning;
class APropSeesaw;

// The base of the player behaviours (0x1110 bytes), still an un-decompiled
// unit (game/APlayerBehaviour.cpp). Its vtable is _vt.16APlayerBehaviour; the declarations
// below are the slots that differ from AAIBehaviour (tools/vtdecl.py). Only
// the members this unit reads are named. The slot signatures are AAIBehaviour's.
class APlayerBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    APlayerBehaviour();
    virtual ~APlayerBehaviour();

    virtual void SetEnabled(TINT a_iEnabled); // slot 4
    virtual void ResetComponent(); // slot 8
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 9
    virtual void OnScheduleStarted(TINT a_iSchedule); // slot 11
    virtual void OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed); // slot 12
    virtual void SelectSchedule(); // slot 14
    virtual TVector4 GetFollowPosition(APlayerEntity **a_ppPlayer, TFLOAT *a_pfDistance); // slot 20
    virtual TINT IsTargetValid(ANTCharEntity *a_pEntity); // slot 27
    virtual TFLOAT GetSightRange(); // slot 29
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual void HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition); // slot 35
    virtual void UpdateEnvironment(); // slot 36
    virtual void SetSelectedEnemy(AAIEnemyNode *a_pTarget); // slot 40
    virtual AAIEnemyNode *ChooseEnemy(); // slot 41
    virtual TINT IsEnemy(ANTCharEntity *a_pEntity); // slot 42
    virtual TFLOAT GetThreatWeight(ANTWorldEntity *a_pEnemy); // slot 43
    virtual TFLOAT GetCombatFollowDistance(); // slot 44
    virtual TFLOAT GetFollowDistance(); // slot 45
    // Slot 47: APlayerEntity's CommandFollow passes itself (unread). Returns
    // the schedule's slot-12 result, or TFALSE.
    virtual TBOOL OnFollowCommand(ANTWorldEntity *a_pCaller); // slot 47
    // Slot 48: offers a_pSeesaw to the behaviour (APlayerBehaviour::OnSeesawCommand reads both; the
    // player's APlayerEntity::CommandUseSeesaw stops at the first that returns TTRUE).
    virtual TBOOL OnSeesawCommand(ANTWorldEntity *a_pEntity, APropSeesaw *a_pSeesaw); // slot 48
    virtual TBOOL OnAttackCommand(TINT a_iUnk, ANTWorldEntity *a_pEntity); // slot 49

    // Non-virtual functions, in the order of the original unit.
    TINT GetHealChance();
    TBOOL ShouldSeekHealth();
    TINT CheckOffScreen();
    TINT ShouldFollow(TBOOL a_bUnk);
    TBOOL IsStandingOnProp();
    void ChooseSchedule();
    TBOOL IsFarFromPlayers();
    TINT ChooseNearbySchedule();
    void StartScriptedMove(const TVector4 &a_rStart, const TVector4 &a_rTarget);
    void EndScriptedMove();
    void AskToFollow();
    void StartUsePodSchedule();
    TINT StartReturnSearch();

    TFLOAT m_afHelpCallTime[4]; // 0xE0
    TINT m_iUnkF0; // 0xF0
    TINT m_iUnkF4; // 0xF4
    TUINT8 m_aUnkF8[8]; // 0xF8
    TVector4 m_vScriptedStart; // 0x100
    TVector4 m_vScriptedTarget; // 0x110
    TFLOAT m_fReturnDelay; // 0x120
    TINT m_iFollowRequested; // 0x124
    APlayerEntity *m_pFollowedPlayer; // 0x128
    ANTWorldEntity *m_pCommandedTarget; // 0x12C
    ATeleportSearch m_oTeleportSearch; // 0x130
};

#endif
