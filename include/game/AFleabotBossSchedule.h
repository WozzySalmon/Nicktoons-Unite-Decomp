#ifndef GAME_AFLEABOTBOSSSCHEDULE_H
#define GAME_AFLEABOTBOSSSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// Fleabot boss's enemy schedule (0x5C bytes). It registers five schedules in
// the table at 0x801295F4 and overrides slots 11, 14-17 of AEnemySchedule.
// The code is in src/game/AFleabotBossSchedule.cpp.
class AFleabotBossSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AFleabotBossSchedule();

    virtual void *GetScheduleData(TINT a_iUnk); // slot 11
    virtual void OnTaskFailed(TINT a_iUnk); // slot 14
    virtual void OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL StartTask(TINT a_iUnk); // slot 16
    virtual void UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    // Stand-in for an inline member removed by the linker (TSTRIPPED).
    static TSTRIPPED TFLOAT StrippedNegOne();

    TINT m_iSequencePushed; // 0x58: set once the "L13_CS2" sequence has been pushed
};

// The schedule's own definition table.
extern AAIScheduleTable<5> g_oFleabotBossSchedules;

#endif
