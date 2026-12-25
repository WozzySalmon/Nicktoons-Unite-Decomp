#ifndef GAME_AJELLYFISHSCHEDULE_H
#define GAME_AJELLYFISHSCHEDULE_H

#include "game/AAISchedule.h"
#include "game/AAIScheduleManager.h"
#include "toshi/TVector4.h"

// A jellyfish's schedule (0x40 bytes), an AAISchedule rather than an enemy
// schedule. InitialiseClass registers six schedules in the table at
// 0x801286BC. The code is in src/game/AJellyFishSchedule.cpp.
class AJellyFishSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    AJellyFishSchedule();

    // Returns the entity that owns this schedule (m_pUnk0C).
    class AJellyFish *GetJellyFish() const;

    // Stand-in for an empty string the original's .rodata keeps after
    // "bad_alloc"; the function that used it was stripped by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    virtual void ResetComponent(); // slot 8
    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17
};

// The schedule definitions filled by InitialiseClass (six records).
extern AAIScheduleTable<6> g_oJellyFishSchedules;

// The goal position attached to a schedule id; AJellyFish reads it in its
// slot 11 and its movement helper (ADoodleLure::GetDoodlePosition).

inline const TCHAR *AJellyFishSchedule::UnkStripped() { return ""; }

#endif
