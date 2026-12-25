#ifndef GAME_AGODDARDISDSCHEDULE_H
#define GAME_AGODDARDISDSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"
#include "game/AAIBehaviour.h"
#include "game/AGoddardISD.h"
#include "game/AGoddardISDData.h"

// Goddard's enemy schedule (0x58 bytes, no data of its own). Its
// InitialiseClass registers four schedules in the table at 0x80128E84; the
// overrides handle the task ids 0x10, 0x71-0x75 and forward the rest to
// AEnemySchedule. The code is in src/game/AGoddardISDSchedule.cpp.
class AGoddardISDSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AGoddardISDSchedule();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17
    virtual TFLOAT GetAttackWaitTime(); // slot 19

    // Stand-ins for inline member functions removed by the linker: their
    // float constants are in this unit's .rodata but no retained code uses
    // them.
    static TSTRIPPED TFLOAT StrippedNegOne();
    static TSTRIPPED TFLOAT StrippedZero();
};

// The schedule definitions filled by InitialiseClass.
extern AAIScheduleTable<4> g_oGoddardISDSchedules;

#endif
