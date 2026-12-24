#ifndef GAME_TUNK7F1C27E4_H
#define GAME_TUNK7F1C27E4_H

#include "toshi/Defines.h"

// The schedule definitions: tables of 0x14-byte records filled by
// fn_7F1C27E4, which ignores its first argument (the id). Each table starts
// with a base id (-1 before the class's InitialiseClass sets it), then its
// records, indexed relative to that id. AAIDefaultSchedules has 12 records
// (lbl_8012CD70), AEnemySchedule's derived schedules their own tables
// (AGiantClamSchedule: 4 at 0x80128BBC).
struct TUnk7F1C27E4Record {
    TINT m_aiUnk[5];

    void Unk7F1C27E4(TINT a_iUnk, const void *a_pUnk0, TINT a_iUnk1,
                     const void *a_pUnk2, TINT a_iUnk2,
                     const void *a_pName);
};

template <int N>
struct TUnk7F1C27E4Table {
    TUnk7F1C27E4Table() { m_iUnk0 = -1; }

    TUnk7F1C27E4Record *Get(TINT a_iId) { TUnk7F1C27E4Record *p = m_aRecords; return &p[a_iId - m_iUnk0]; }

    TINT m_iUnk0;
    TUnk7F1C27E4Record m_aRecords[N];
};

// A schedule's task list: pairs of a task id and a float (2.3f, 1.0f, ...).
struct TUnk7F1C2378Pair {
    TINT m_iUnk0;
    TFLOAT m_fUnk4;
};

// The manager object AAISchedule keeps at 0x18, built by fn_7F1C2810 (0x14
// bytes: it has a vtable pointer at 0x10). Its task override is the pair at
// m_iUnk0 in m_pUnk4, and m_fUnkC is the current task's time.
struct AAIScheduleManager {
    AAIScheduleManager();
    // Slot 0 of its vtable (lbl_80098388): adds to the current task's time.
    virtual void Unk7F1C2844(TFLOAT a_fDelta);

    TINT m_iUnk0;                  // 0x0
    const TUnk7F1C2378Pair **m_pUnk4; // 0x4: points to the task table
    TINT m_iUnk8;                  // 0x8
    TFLOAT m_fUnkC;                // 0xC

    // AJellyFishHarvesterSchedule's slot 17 reads the pair at m_iUnk0
    // (defined in game/AAISchedule.h: its 0.0f isn't in this class's unit).
    TFLOAT Unk7F0E8424() const;
    TFLOAT Unk7F0E8438() const TSTRIPPED;

    // The current task's id (-1 with no schedule).
    TINT GetCurrentTask() const TSTRIPPED;
    // The current schedule's id (-1 with none).
    TINT GetSchedule() const TSTRIPPED;
    // The current schedule's record (TUnk7F1C27E4Record's layout).
    const TINT *GetRecord() const TSTRIPPED;

    // Updates the current task's time from the task-pair table.
    void Unk7F1C28E8();
    void Unk7F1C2854();
    // The current task pair is the table's last.
    TBOOL IsLastTask() const TSTRIPPED;
    // Moves on to the next task pair (unless the last is current).
    void Unk7F1C286C();
    // Sets the task table and its index, then resets the time.
    void Unk7F1C28BC(const TUnk7F1C2378Pair **a_ppUnk4, TINT a_iUnk8);
};

inline TFLOAT AAIScheduleManager::Unk7F0E8438() const
{
    return m_fUnkC;
}

inline TINT AAIScheduleManager::GetCurrentTask() const
{
    return m_pUnk4 != TNULL ? (*m_pUnk4)[m_iUnk0].m_iUnk0 : -1;
}

inline TINT AAIScheduleManager::GetSchedule() const
{
    return m_pUnk4 != TNULL ? m_iUnk8 : -1;
}

inline const TINT *AAIScheduleManager::GetRecord() const
{
    return (const TINT *)m_pUnk4;
}

inline TBOOL AAIScheduleManager::IsLastTask() const
{
    return m_pUnk4 != TNULL ? m_iUnk0 == ((const TINT *)m_pUnk4)[1] - 1 : TFALSE;
}

#endif
