#ifndef GAME_AGIANTCLAMSCHEDULE_H
#define GAME_AGIANTCLAMSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// A giant clam's enemy schedule (0x58 bytes). InitialiseClass registers four
// schedules ("GClamSchedule_Scare", "_Snap", "_Trampoline", "_Idle") in the
// table at 0x80128BBC; the three overrides handle the schedule IDs 0x5B-0x5E.
// The code is in src/game/AGiantClamSchedule.cpp.
class AGiantClamSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AGiantClamSchedule();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    // Stand-in for an inline member removed by the linker (TSTRIPPED).
    static TSTRIPPED TFLOAT StrippedConstant();
};

#endif
