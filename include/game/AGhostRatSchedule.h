#ifndef GAME_AGHOSTRATSCHEDULE_H
#define GAME_AGHOSTRATSCHEDULE_H

#include "game/AEnemySchedule.h"
#include "game/AGhostRat.h"

class AGhostRat;
// A ghost rat's enemy schedule (0x60 bytes). InitialiseClass registers the
// five schedules "GhostRatSchedule_Idle", "_Wander", "_WanderBack", "_Hide"
// and "_Death" in the table at 0x80129390; the overrides handle the schedule
// ids 0x0F and 0x6C-0x6F. The code is in src/game/AGhostRatSchedule.cpp.
class AGhostRatSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AGhostRatSchedule();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    // Non-virtual helper: the component's owner pointer at 0x0C points at
    // AGhostRat+0x10, so subtract 0x10 to get the rat.
    AGhostRat *GetRat();

    static TSTRIPPED TFLOAT StrippedConstant();

    TFLOAT m_fHiddenTimeLeft; // 0x58
    TFLOAT m_fWanderRepathTime; // 0x5C
};

extern AAIScheduleTable<6> g_oGhostRatSchedules;

#endif
