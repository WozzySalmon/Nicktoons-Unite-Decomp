#ifndef GAME_AZOMBIESCHEDULE_H
#define GAME_AZOMBIESCHEDULE_H

#include "game/AAISchedule.h"
#include "game/AAIScheduleManager.h"

class AAIBehaviour;

// A zombie's AI schedule (0x44 bytes): AAISchedule plus the random delay in
// m_fDelay. InitialiseClass registers the eight "ZombieSchedule_*" schedules
// (0x7F..0x86) in the table at 0x8012C6D8. The code is in
// src/game/AZombieSchedule.cpp.
class AZombieSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    AZombieSchedule();
    virtual ~AZombieSchedule(); // slot 7: inline, its code is in this unit

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17
    virtual void FinishTask(TINT a_iTask); // slot 18

    // The two one-instruction helpers in this unit.
    void *GetZombie();
    AAIBehaviour *GetBehaviour();

    TFLOAT m_fDelay; // 0x40: delay set by slot 16, tested by slot 17

    // Stand-in for an inline member removed by the linker: its -1.0f is in
    // this unit's .rodata but no retained code uses it.
    static TSTRIPPED TFLOAT StrippedNegOne();
};

inline AZombieSchedule::~AZombieSchedule() {}

extern AAIScheduleTable<8> g_oZombieSchedules;

#endif
