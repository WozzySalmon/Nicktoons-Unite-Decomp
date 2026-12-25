#ifndef GAME_ACALAMITOUS_SCHEDULE_H
#define GAME_ACALAMITOUS_SCHEDULE_H

#include "game/AEnemySchedule.h"

// Calamitous's enemy schedule. InitialiseClass registers the eight schedules
// (Calamitous_Stage1..Stage4B, _Cycle, _Stunned and _Summon) in the table at
// 0x80129E44; the three overrides handle the task ids 0xAB..0xB1.
// The code is in src/game/ACalamitousSchedule.cpp.
class ACalamitousSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    ACalamitousSchedule();
    virtual ~ACalamitousSchedule();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    // Stand-in for a function the original linker removed; only its
    // -1.0f stays in .rodata.
    static TSTRIPPED TFLOAT UnkStrippedConstant();
};

#endif
