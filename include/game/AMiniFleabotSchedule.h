#ifndef GAME_AMINIFLEABOTSCHEDULE_H
#define GAME_AMINIFLEABOTSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// A mini fleabot's enemy schedule (0x60 bytes). InitialiseClass registers
// the "MiniFleabot_Missile" and "MiniFleabot_Move" schedules in the table at
// 0x80129520. It keeps a random delay in m_fWaitTime, stepped by m_iNumWaits.
// The code is in src/game/AMiniFleabotSchedule.cpp.
class AMiniFleabotSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AMiniFleabotSchedule();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    TFLOAT m_fWaitTime; // 0x58
    TINT m_iNumWaits;   // 0x5C

    // Stand-in for an inline member removed by the linker: its -1.0f is
    // in this unit's .rodata but no retained code uses it.
    static TSTRIPPED TFLOAT StrippedNegOne();
};

// The schedule definitions filled by InitialiseClass.
extern AAIScheduleTable<2> g_oMiniFleabotSchedules;

#endif
