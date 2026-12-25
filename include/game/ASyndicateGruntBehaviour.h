#ifndef GAME_ASYNDICATEGRUNTBEHAVIOUR_H
#define GAME_ASYNDICATEGRUNTBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"

class ASyndicateGruntSchedule;
class AAIEnemyNode;

// The syndicate grunt's AI behaviour (0x130 bytes), in
// src/game/ASyndicateGruntBehaviour.cpp. It chooses the grunt's next schedule
// from its target's state (slot 14), translates schedule ids into the
// entity's movement states (slot 33), and keeps the owner's target and its
// request count in the list manager at g_oSyndicateGruntTargets (slots 40, 63 and 65).
// Slot 67 writes a normalized offset towards the current target; the grunt's
// schedule calls it for its flee task. Only the slots that differ from
// AEnemyBehaviour (tools/vtdiff.py against _vt.15AEnemyBehaviour) are declared here.
class ASyndicateGruntBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    ASyndicateGruntBehaviour();
    virtual ~ASyndicateGruntBehaviour();

    virtual void OnScheduleFinished(TINT a_iId, TBOOL a_bFailed); // slot 12
    virtual void SelectSchedule(); // slot 14
    virtual TFLOAT GetSightRange(); // slot 29
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual void SetSelectedEnemy(AAIEnemyNode *a_pNode); // slot 40
    virtual AAIEnemyNode *ChooseEnemy(); // slot 41
    virtual TBOOL GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iWeapon); // slot 60
    virtual TFLOAT GetPersonalSpaceFactor(); // slot 62
    virtual TINT OnHitByAttack(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 63
    virtual TINT OnAttackedByPlayer(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 65
    virtual TBOOL GetRetreatPosition(TVector4 *a_pOut, TINT a_iUnk); // slot 67

    // No Toshi decomp has the helpers below.
    void ChooseRetreat();
    void SetAttackState(ANTCharEntity *a_pTarget, TINT a_iState);
    TINT GetRangeZone(TFLOAT a_fDistance);
    void GetUnstuck();
    TINT CountAttackers(ANTCharEntity *a_pTarget);
    TINT RegisterAttacker(ANTCharEntity *a_pTarget);

    // Stand-ins for functions the original linker removed: their constants
    // are in this unit's .rodata.
    TFLOAT UnkStripped() TSTRIPPED;

    TINT m_iTargetRequestState; // 0x120: the current target-request state
    TUINT8 m_aUnk124[0xC]; // 0x124..0x12F
};

#endif
