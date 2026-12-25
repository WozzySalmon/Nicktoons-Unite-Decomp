#ifndef GAME_AAISCHEDULEMANAGER_H
#define GAME_AAISCHEDULEMANAGER_H

#include "toshi/Defines.h"

// The schedule definitions: tables of 0x14-byte records filled by
// AAIScheduleRecord::SetSchedule, which ignores its first argument (the id). Each table starts
// with a base id (-1 before the class's InitialiseClass sets it), then its
// records, indexed relative to that id. AAIDefaultSchedules has 12 records
// (g_oDefaultSchedules), AEnemySchedule's derived schedules their own tables
// (AGiantClamSchedule: 4 at 0x80128BBC).
struct AAIScheduleRecord {
    TINT m_aiUnk[5];

    void SetSchedule(TINT a_iUnk, const void *a_pUnk0, TINT a_iUnk1,
                     const void *a_pUnk2, TINT a_iUnk2,
                     const void *a_pName);
};

template <int N>
struct AAIScheduleTable {
    AAIScheduleTable() { m_iFirstId = -1; }

    AAIScheduleRecord *Get(TINT a_iId) { AAIScheduleRecord *p = m_aRecords; return &p[a_iId - m_iFirstId]; }

    TINT m_iFirstId;
    AAIScheduleRecord m_aRecords[N];
};

// A schedule's task list: pairs of a task id and a float (2.3f, 1.0f, ...).
struct AAITask {
    TINT m_iTask;
    TFLOAT m_fTimeLimit;
};

// The manager object AAISchedule keeps at 0x18, built by AAIScheduleManager::AAIScheduleManager
// (0x14 bytes: it has a vtable pointer at 0x10). Its task override is the pair at
// m_iUnk0 in m_ppTasks, and m_fTaskTime is the current task's time.
struct AAIScheduleManager {
    AAIScheduleManager();
    // Slot 0 of its vtable (lbl_80098388): adds to the current task's time.
    virtual void Update(TFLOAT a_fDelta);

    TINT m_iTaskIndex;                  // 0x0
    const AAITask **m_ppTasks; // 0x4: points to the task table
    TINT m_iSchedule;                  // 0x8
    TFLOAT m_fTaskTime;                // 0xC

    // AJellyFishHarvesterSchedule's slot 17 reads the pair at m_iUnk0
    // (defined in game/AAISchedule.h: its 0.0f isn't in this class's unit).
    TFLOAT GetTaskTimeLimit() const;
    TFLOAT GetTaskTime() const TSTRIPPED;

    // The current task's id (-1 with no schedule).
    TINT GetCurrentTask() const TSTRIPPED;
    // The current schedule's id (-1 with none).
    TINT GetSchedule() const TSTRIPPED;
    // The current schedule's record (AAIScheduleRecord's layout).
    const TINT *GetRecord() const TSTRIPPED;

    // Updates the current task's time from the task-pair table.
    void ExpireTask();
    void Reset();
    // The current task pair is the table's last.
    TBOOL IsLastTask() const TSTRIPPED;
    // Moves on to the next task pair (unless the last is current).
    void AdvanceTask();
    // Sets the task table and its index, then resets the time.
    void SetScheduleList(const AAITask **a_ppUnk4, TINT a_iSchedule);
};

inline TFLOAT AAIScheduleManager::GetTaskTime() const
{
    return m_fTaskTime;
}

inline TINT AAIScheduleManager::GetCurrentTask() const
{
    return m_ppTasks != TNULL ? (*m_ppTasks)[m_iTaskIndex].m_iTask : -1;
}

inline TINT AAIScheduleManager::GetSchedule() const
{
    return m_ppTasks != TNULL ? m_iSchedule : -1;
}

inline const TINT *AAIScheduleManager::GetRecord() const
{
    return (const TINT *)m_ppTasks;
}

inline TBOOL AAIScheduleManager::IsLastTask() const
{
    return m_ppTasks != TNULL ? m_iTaskIndex == ((const TINT *)m_ppTasks)[1] - 1 : TFALSE;
}

#endif
