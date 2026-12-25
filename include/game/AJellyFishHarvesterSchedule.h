#ifndef GAME_AJELLYFISH_HARVESTER_SCHEDULE_H
#define GAME_AJELLYFISH_HARVESTER_SCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// A jellyfish harvester's enemy schedule (0x58 bytes). InitialiseClass
// registers "JFHarvesterSchedule_Face", "_Chase" and "_SpitOut" in the table
// at 0x80128CDC. The code is in src/game/AJellyFishHarvesterSchedule.cpp.
class AJellyFishHarvesterSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AJellyFishHarvesterSchedule();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17
    virtual void FinishTask(TINT a_iTask); // slot 27 (new)

    // Stand-in for an inline member removed by the linker.
    static TSTRIPPED TFLOAT StrippedConstant();
};

// The schedule's own definition table.
extern AAIScheduleTable<3> g_oJellyFishHarvesterSchedules;

#endif
