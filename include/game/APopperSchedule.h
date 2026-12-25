#ifndef GAME_APOPPERSCHEDULE_H
#define GAME_APOPPERSCHEDULE_H

#include "game/AEnemySchedule.h"

// A popper's enemy schedule (0x58 bytes). InitialiseClass registers the
// schedules 0x6C-0x6E ("Popper_Turn", "Popper_FastMissile",
// "Popper_SlowMissile") in the table at 0x801296F8. The code is in
// src/game/APopperSchedule.cpp.
class APopperSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    APopperSchedule();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    // Stand-in for an inline member removed by the original linker; it emits
    // the -1.0f that follows the two constants used by the overrides.
    static TSTRIPPED TFLOAT StrippedConstant();
};

#endif
