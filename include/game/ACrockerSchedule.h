#ifndef GAME_ACROCKERSCHEDULE_H
#define GAME_ACROCKERSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// Crocker's enemy schedule (0x58 bytes). InitialiseClass registers the
// schedules 0x90..0x9D ("Crocker_Fall" ... "Crocker_Stage3PatternB") in the
// table at 0x80129BC0; the overrides translate task ids 0x9..0xAA into
// behaviour searches and state changes. The code is in
// src/game/ACrockerSchedule.cpp. The names of the virtual functions come
// from AEnemySchedule.h.
class ACrockerSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    ACrockerSchedule();
    virtual ~ACrockerSchedule();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual TBOOL StartSchedule(TINT a_iSchedule); // slot 12
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    // Passes the current task's id to slot 14.
    void FailCurrentTask();
};

// The schedule definitions built by InitialiseClass.
extern AAIScheduleTable<14> g_oUnkCrockerScheduleTable;

#endif
