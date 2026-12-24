#ifndef GAME_AGHOSTRATSCHEDULE_H
#define GAME_AGHOSTRATSCHEDULE_H

#include "game/AEnemySchedule.h"
#include "game/AGhostRat.h"

// A ghost rat's enemy schedule (0x60 bytes). InitialiseClass registers the
// five schedules "GhostRatSchedule_Idle", "_Wander", "_WanderBack", "_Hide"
// and "_Death" in the table at 0x80129390; the overrides handle the schedule
// ids 0x0F and 0x6C-0x6F. The code is in src/game/AGhostRatSchedule.cpp.
class AGhostRatSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AGhostRatSchedule();

    virtual void *GetScheduleData(TINT a_iUnk); // slot 11
    virtual void OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL StartTask(TINT a_iUnk); // slot 16
    virtual void UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    // Non-virtual helper: the component's owner pointer at 0x0C points at
    // AGhostRat+0x10, so subtract 0x10 to get the rat.
    void *Unk7F0F87D8();

    static TSTRIPPED TFLOAT StrippedConstant();

    TFLOAT m_fUnk58; // 0x58
    TFLOAT m_fUnk5C; // 0x5C
};

extern TUnk7F1C27E4Table<6> g_oUnk80129390;

#endif
