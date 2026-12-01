#ifndef GAME_ACROCKERSCHEDULE_H
#define GAME_ACROCKERSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// Crocker's enemy schedule (0x58 bytes). InitialiseClass registers the
// schedules 0x90..0x9D ("Crocker_Fall" ... "Crocker_Stage3PatternB") in the
// table at 0x80129BC0; the overrides translate task ids 0x9..0xAA into
// behaviour searches and state changes. The code is in
// src/game/ACrockerSchedule.cpp. The names of the virtual functions come
// from AEnemySchedule.h; the other functions only have address names.
class ACrockerSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    ACrockerSchedule();
    virtual ~ACrockerSchedule();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual TBOOL Unk7F1C1548(TINT a_iUnk); // slot 12
    virtual void Unk7F1C0B78(TINT a_iUnk); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    // Passes the current task's id to slot 14.
    void Unk7F113820();

    // Called with the schedule as its this pointer at 0x7F113488; its body
    // is in ACrocker's unit, written there as a function of the boss (it
    // reads the stage at 0x410).
    TFLOAT Unk7F110898() __asm__("Unk7F110898__FPC8ACrocker");
};

// The schedule definitions built by InitialiseClass.
extern TUnk7F1C27E4Table<14> g_oUnkCrockerScheduleTable;

#endif
