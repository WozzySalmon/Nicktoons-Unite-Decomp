#ifndef GAME_AGORILLASCHEDULE_H
#define GAME_AGORILLASCHEDULE_H

#include "game/AAISchedule.h"
#include "game/AAIScheduleManager.h"

// A gorilla's enemy-independent schedule (0x40 bytes, no data of its own).
// InitialiseClass registers one schedule "GorillaSchedule_Recoil" (id 0x88)
// in the table at 0x8012C884. The code is in src/game/AGorillaSchedule.cpp.
class AGorillaSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    AGorillaSchedule();
    virtual ~AGorillaSchedule() {}

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    TBOOL HasTaskTimedOut();

    // An inline member the original linker removed: its "" is the four
    // zero bytes after "bad_alloc" in this unit's .rodata (as in AActorGary.h).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AGorillaSchedule::UnkStripped() { return ""; }

// The single schedule definition built by InitialiseClass.
extern AAIScheduleTable<1> g_oGorillaSchedules;

#endif
