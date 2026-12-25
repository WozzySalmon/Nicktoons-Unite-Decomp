#ifndef GAME_ADOODLEBOBSCHEDULE_H
#define GAME_ADOODLEBOBSCHEDULE_H

#include "game/AAIDefaultSchedules.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"

// The 0x18 bytes at 0x801278F0: a base id followed by one record of the
// default-schedule table (the class registers the schedule numbered 0x7d).
struct ADoodleBobScheduleTable {
    ADoodleBobScheduleTable() { m_iUnk0 = -1; }

    TINT m_iUnk0;
    AAIScheduleRecord m_oRecord;
};

// DoodleBob's AI schedule (0x40 bytes). tools/vtdecl.py against
// _vt.11AAISchedule shows that only slots 11, 16 and 17 differ;
// the other slots and all the data come from AAISchedule. The code is in
// game/ADoodleBobSchedule.cpp.
class ADoodleBobSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    ADoodleBobSchedule();
    virtual ~ADoodleBobSchedule(); // slot 3

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    // An inline member the original linker removed: its "" is the four
    // zero bytes after "bad_alloc" in this unit's .rodata (as in AActorGary.h).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *ADoodleBobSchedule::UnkStripped() { return ""; }

extern ADoodleBobScheduleTable s_oDoodleBobSchedules;

#endif
