#ifndef GAME_ASYNDICATEGRUNT_SCHEDULE_H
#define GAME_ASYNDICATEGRUNT_SCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// The syndicate grunt's enemy schedule (0x58 bytes, no data of its own).
// Its InitialiseClass registers six schedules in the table at 0x80128100;
// the code is in src/game/ASyndicateGruntSchedule.cpp.
class ASyndicateGruntSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    ASyndicateGruntSchedule();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17
    // The original's slot-17 code also reads a delta time in f1, which the
    // shared declaration does not have; its body is kept under its address.
    void Unk7F0CCB68(TINT a_iUnk, TFLOAT a_fUnk);
    virtual TFLOAT GetAttackWaitTime(); // slot 19
    virtual TBOOL IsEnemyInMeleeRange(); // slot 27

    // The unused -1.0f between the slot-19 constant and the vtable.
    static TSTRIPPED TFLOAT StrippedNegOne();
};

extern AAIScheduleTable<6> g_oSyndicateGruntSchedules;

#endif
