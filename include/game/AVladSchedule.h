#ifndef GAME_AVLADSCHEDULE_H
#define GAME_AVLADSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// Vlad's enemy schedule (0x58 bytes, no data of its own). InitialiseClass
// registers five schedules ("Vlad_Summon", "_Shield", "_Teleport", "_Cluster",
// "_Missile") in the table at 0x8012913C. The code is in
// src/game/AVladSchedule.cpp.
class AVladSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    virtual ~AVladSchedule() {} // slot 3, written out of line in this unit

    AVladSchedule();

    virtual void *GetScheduleData(TINT a_iUnk); // slot 11
    virtual void OnTaskFailed(TINT a_iUnk); // slot 14
    virtual void OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL StartTask(TINT a_iUnk); // slot 16
    virtual void UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    // Stand-ins for inline members removed by the linker (TSTRIPPED).
    static TSTRIPPED TFLOAT StrippedConstant();
    static TSTRIPPED void StrippedTasks();
};

// The schedule-definition table at g_oVladSchedules (five records, ids 0x4F-0x53).
extern AAIScheduleTable<5> g_oVladSchedules;
extern const TINT g_iVladTeleportInterrupt __asm__("g_iVladTeleportInterrupt");

#endif
