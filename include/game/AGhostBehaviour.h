#ifndef GAME_AGHOSTBEHAVIOUR_H
#define GAME_AGHOSTBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AGhostData.h"
#include "game/AZombieBase.h"

class ANTWorldEntity;
class AEnemy;
class AGhostSchedule;
class TVector4;
class AZombieBehaviour;
class AGhostTuning;
class AAIEnemyNode;

// The behaviour of the ghosts (0x130 bytes), in
// src/game/AGhostBehaviour.cpp (was game/AGhostBehaviour.cpp). Its vtable is
// _vt.15AGhostBehaviour: tools/vtdiff.py against AEnemyBehaviour's vtable lists the
// overrides below and the new slot 67. The class owns a target (a zombie or
// another world entity) at 0x124 and its pursuit state at 0x120.
class AGhostBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AGhostBehaviour();
    virtual ~AGhostBehaviour();

    virtual void OnScheduleStarted(TINT a_iSchedule);          // slot 11
    virtual void OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed); // slot 12
    virtual void SelectSchedule();                     // slot 14
    virtual TFLOAT GetSightRange();                   // slot 29
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual TBOOL HandleTaskEnd(TINT a_iSchedule, TINT a_iTask, TBOOL a_bFailed); // slot 34
    virtual void SetSelectedEnemy(AAIEnemyNode *a_pTarget); // slot 40
    virtual TBOOL GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iWeapon); // slot 60
    virtual TINT GetNumPointsAroundTarget();                     // slot 61
    virtual TFLOAT GetPersonalSpaceFactor();                  // slot 62
    virtual TINT OnHitByAttack(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 63
    virtual TINT OnAttackedByPlayer(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 65
    virtual TBOOL OnHitFromPosition(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 66
    // Slot 67: AGhost's slot 179 passes its own arguments on; this ignores them.
    virtual void OnPossessedHit(void *a_pAttacker, TINT a_iAttack, const TVector4 *a_pPosition); // slot 67

    AEnemy *GetGhostEnemy();
    // The ghost that owns this behaviour (m_pUnk0C is its ANTCharEntity part,
    // 0x10 into the AGhost); the -0x10 folds into field offsets.
    AGhost *GetGhost() const TSTRIPPED;
    void SelectCombatSchedule();
    void SelectPossessSchedule();
    // Returns by value (r3 is the result, r4 is this).
    TVector4 FindDashPosition();
    TINT ChooseWeapon(TFLOAT a_fDistance);
    TINT FindPossessTarget();
    void ReleaseTarget();
    void CancelPossession();
    TBOOL SetPossessTarget(ANTWorldEntity *a_pEntity);
    TBOOL CanPossess(void *a_pEntity);
    // Functions the original linker removed: their constants stay in
    // .rodata (0.0f and 3.5f before CanPossess's 0.0f, -1.0f after it,
    // just before the vtable).
    static TSTRIPPED TFLOAT StrippedZero();
    static TSTRIPPED TFLOAT StrippedThreeAndAHalf();
    static TSTRIPPED TFLOAT StrippedNegOne();

    TINT m_iPursuitState;       // 0x120: pursuit state (0, 1 or 2)
    ANTWorldEntity *m_pPossessTarget;      // 0x124: the target entity
    TUINT8 m_aUnk128[0x8]; // 0x128..0x12F
};

// The two inline slots and the inline destructor, emitted after the static
// initialiser (like the original's AGhostBehaviour::~AGhostBehaviour/AD60/AD70).
inline AGhostBehaviour::~AGhostBehaviour() {}
inline TFLOAT AGhostBehaviour::GetSightRange() { return AGhostData::ms_pSingleton->m_pTuning->m_fUnkC; }
inline TFLOAT AGhostBehaviour::GetPersonalSpaceFactor() { return 1.3f; }

inline AGhost *AGhostBehaviour::GetGhost() const { return (AGhost *)((TUINT8 *)m_pOwner - 0x10); }

#endif
