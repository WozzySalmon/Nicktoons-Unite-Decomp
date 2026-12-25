#ifndef GAME_AWALKERSCHEDULE_H
#define GAME_AWALKERSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// The walking enemy's schedule (0x5C bytes, parent AEnemySchedule). It
// registers five schedules (ids 0x55-0x59: Summon, JumpSlam, Charge,
// GhostBlast, Teleport) in the table at 0x80129240. The code is in
// src/game/AWalkerSchedule.cpp.
class AWalkerSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AWalkerSchedule();

    void OnCatchMissed();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    // Stand-in for an inline member removed by the linker (TSTRIPPED).
    static TSTRIPPED TFLOAT StrippedNegOne();

    // The four zero bytes after "bad_alloc" are this inline member's empty
    // string; the function itself was removed by the original's linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    TFLOAT m_fWalkerTaskTime; // 0x58
};

// The schedule's own definition table.
extern AAIScheduleTable<5> g_oWalkerSchedules;

inline const TCHAR *AWalkerSchedule::UnkStripped() { return ""; }

#endif
