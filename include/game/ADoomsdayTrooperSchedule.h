#ifndef GAME_ADOOMSDAYTROOPERSCHEDULE_H
#define GAME_ADOOMSDAYTROOPERSCHEDULE_H

#include "game/AEnemySchedule.h"
#include "game/ANTWorldEntity.h"

// The Doomsday trooper's enemy schedule (0x58 bytes, no data of its own).
// InitialiseClass registers seven schedules (ids 0x19-0x20) in the table at
// 0x80128438. The code is in src/game/ADoomsdayTrooperSchedule.cpp.
class ADoomsdayTrooperSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    ADoomsdayTrooperSchedule();
    virtual ~ADoomsdayTrooperSchedule(); // slot 3, written inline

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual TFLOAT GetAttackWaitTime(); // slot 19
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    // Stand-in for a removed inline member whose -1.0f is in this unit's
    // .rodata but is not used by any retained function.
    static TSTRIPPED TFLOAT UnkStrippedNegOne();
};

// The definitions filled by InitialiseClass.
extern AAIScheduleTable<8> g_oDoomsdayTrooperSchedules;

#endif
