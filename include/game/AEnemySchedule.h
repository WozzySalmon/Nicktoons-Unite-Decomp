#ifndef GAME_AENEMYSCHEDULE_H
#define GAME_AENEMYSCHEDULE_H

#include "game/AAISchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/AAIScheduleManager.h"

class AEnemy;
class AEnemyBehaviour;

// Placeholder for AEnemySchedule, for the derived schedules. Only what the
// schedules' code shows is declared. AAISchedule comes from AAISchedule.h;
// the slots below are the ones whose function differs from its vtable
// _vt.11AAISchedule (tools/vtdecl.py against _vt.14AEnemySchedule), with the
// signatures the derived schedules' code proves. The constructor's code is
// in src/game/AEnemySchedule.cpp.
class AEnemySchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    virtual ~AEnemySchedule() {} // slot 3
    AEnemySchedule();

    // Inherited virtual slots 15 and 16 (main's declarations carry the
    // original fn_ names for other units' calls).

    // Returns the AI behaviour at 0x20 (fn_7F0C59F8).
    AEnemyBehaviour *GetEnemyBehaviour();
    AEnemy *GetEnemy() const;
    TBOOL StartKnockbackTask();
    TBOOL IsKnockbackDone(TFLOAT a_fDeltaTime);

    virtual void ResetComponent(); // slot 8
    // fn_7F0E2468 uses this slot's id and returns the schedule-table record.
    virtual void *GetScheduleData(TINT a_iUnk); // slot 11
    virtual TBOOL StartSchedule(TINT a_iUnk); // slot 12
    // fn_7F0E23DC calls slot 15 with (id, 0).
    virtual void OnTaskFailed(TINT a_iUnk); // slot 14
    // Slots 15 and 16 are inherited from AAISchedule; this unit overrides
    // their bodies without repeating main's __asm__ labels.
    virtual void OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk);
    virtual TBOOL StartTask(TINT a_iUnk);
    virtual void UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
    // fn_7F0E23DC calls slot 18 and tests its result.
    virtual TBOOL IsTaskTimeUp(); // slot 18
    virtual TFLOAT GetAttackWaitTime(); // slot 19: the original returns a float in f1
    virtual TFLOAT GetBackOffDistance(); // slot 20
    virtual TFLOAT Unk7F0C7618(); // slot 21
    virtual TFLOAT GetRepathTime(); // slot 22
    // APhaseSoldierSchedule's override returns 0.7f from this slot.
    virtual TFLOAT GetAttackMoveTime(); // slot 23
    virtual TFLOAT GetMinJumpTime(); // slot 24
    virtual TFLOAT GetTask28Time(); // slot 25
    virtual TFLOAT GetTask29Time(); // slot 26

    // Registers the enemy's task ids 0x0D-0x17 with the given table.
    void SetKnockbackInterrupts(const void *a_pUnk);

    TFLOAT m_fTaskTime;   // 0x40: task override / random delay
    TFLOAT m_fAttackTimeLeft;   // 0x44: the current attack's remaining time
    TFLOAT m_fRepathTime;   // 0x48
    TUINT8 m_aUnk4C[0x8]; // 0x4C..0x53
    TINT m_iKnockbackTask;     // 0x54: the task chosen by StartKnockbackTask
};

inline TFLOAT AEnemySchedule::GetAttackWaitTime() { return 0.5f; }
inline TFLOAT AEnemySchedule::GetBackOffDistance() { return 2.5f; }
inline TFLOAT AEnemySchedule::Unk7F0C7618() { return 0.4f; }
inline TFLOAT AEnemySchedule::GetRepathTime() { return 0.3f; }
inline TFLOAT AEnemySchedule::GetAttackMoveTime() { return 0.4f; }
inline TFLOAT AEnemySchedule::GetMinJumpTime() { return 0.3f; }
inline TFLOAT AEnemySchedule::GetTask28Time() { return 0.3f; }
inline TFLOAT AEnemySchedule::GetTask29Time() { return 0.97f; }
inline TBOOL AEnemySchedule::IsTaskTimeUp()
{
    TBOOL bResult = 0;
    if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit())
        bResult = 1;
    return bResult;
}

// AGiantClamSchedule's table of schedule definitions.
extern AAIScheduleTable<4> g_oGiantClamSchedules;

#endif
