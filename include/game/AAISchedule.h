#ifndef GAME_AAISCHEDULE_H
#define GAME_AAISCHEDULE_H

#include "game/ANTEntityComponent.h"
#include "game/AAIScheduleManager.h"
#include "toshi/T2Map.h"

inline TFLOAT AAIScheduleManager::GetTaskTimeLimit() const
{
    if (m_ppTasks != TNULL)
        return (*m_ppTasks)[m_iTaskIndex].m_fTimeLimit;
    return 0.0f;
}

// The two schedule base classes, both in game/Unk7F1C01DC.cpp (not
// decompiled yet). AAISchedulePure (0x18 bytes, no runtime class) adds no
// data to ANTEntityComponent; its vtable is never stored (AAISchedule's
// constructor overwrites it), so the slots it introduces can't be told
// apart from AAISchedule's and are all declared in AAISchedule.
class AAISchedulePure : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    virtual ~AAISchedulePure() {}

    // Slot 11 (OpenToshi's TranslateSchedule): the schedule record of a
    // schedule id.
    virtual void *GetScheduleData(TINT a_iUnk) = 0;
};

// The custom interrupts of one schedule (OpenToshi's T2Vector of
// CustomInterrupt, MAX_CUSTOM_INTERRUPTS 10): the map's nodes copy it with
// no constructor, so it is a plain struct; its two members are written out
// of line in game/AAISchedule.cpp, as template members.
template <class T, TINT MaxSize>
struct AAIScheduleInterruptList {
    TINT Size() const;
    // The next free item (the count goes up by one).
    T *PushBack();

    TINT m_iNumElements; // 0x0
    T m_aItems[MaxSize]; // 0x4
};

// The schedule-id comparison of the custom-interrupt map.
struct AAIScheduleComparator {
    static TINT Compare(TINT a_iA, TINT a_iB) { return a_iA - a_iB; }
};

// A schedule (0x40 bytes, OpenToshi's AAISchedule): APlayerSchedule and
// AEnemySchedule derive from it. It runs the tasks of the current schedule
// (the manager at 0x18 keeps the task table and the task's time) and asks
// the behaviour at 0x20 to pick a new one when it is over. Its vtable is
// _vt.11AAISchedule; the slots keep their address names (11-17 are new). The
// code is in src/game/AAISchedule.cpp.
class AAISchedule : public AAISchedulePure {
    TDECLARE_CLASS();

public:
    // A list of schedules that can interrupt a schedule.
    struct CustomInterrupt {
        const TINT *m_pSchedules; // 0x0
        TINT m_iNumSchedules;     // 0x4
    };

    typedef AAIScheduleInterruptList<CustomInterrupt, 10> CustomInterruptList;
    typedef T2Map<TINT, CustomInterruptList, AAIScheduleComparator> CustomInterruptMap;

    AAISchedule();
    virtual ~AAISchedule(); // slot 3

    // ResetComponent: finds the behaviour and the navigator components.
    virtual void ResetComponent(); // slot 8
    // Tick: runs the current task, or lets the behaviour choose a schedule.
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 9

    // Slot 11: the default schedules' records (AEnemySchedule returns its own
    // tables' records).
    virtual void *GetScheduleData(TINT a_iUnk); // slot 11
    // Slot 12 (StartSchedule): returns the active flag at 0x1C.
    virtual TBOOL StartSchedule(TINT a_iUnk); // slot 12
    // Slot 13 (CanScheduleInterrupt): searches the schedule's own and custom
    // interrupt lists for a_iUnk.
    virtual TBOOL CanScheduleInterrupt(TINT a_iUnk); // slot 13
    // Slot 14 (OnTaskFailed).
    virtual void OnTaskFailed(TINT a_iUnk); // slot 14
    // Slot 15 (OnTaskFinished): AGiantClamSchedule passes (id, 0).
    virtual void OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    // Slot 16 (StartTask): AJimmySchedule passes 0x12.
    virtual TBOOL StartTask(TINT a_iUnk); // slot 16
    // Slot 17 (UpdateTask).
    virtual void UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    // Registers the schedules allowed to interrupt a_eSchedule
    // (AppendCustomInterruptToSchedule); the game's derived schedules use it
    // for the custom interrupts in their constructor.
    void AppendCustomInterruptToSchedule(TINT a_eSchedule, const TINT *a_pSchedules, TINT a_iNumSchedules);
    // Follows the navigator: finishes or fails the task when it stops, and
    // tells the owner when its moving state changes.
    void UpdateMoveTask(TFLOAT a_fDeltaTime);
    // The owner's state for the current move: 0x14 on the ground (flag 4 of
    // the owner's 0x84), else 1.
    TINT GetMoveState();

    AAIScheduleManager *m_pManager; // 0x18: the schedule manager (fn_7F1C2810)
    TINT m_iRunning;          // 0x1C: TTRUE while a schedule runs
    class AAIBehaviour *m_pBehaviour; // 0x20: the behaviour that runs this schedule
    class AAINavigator *m_pNavigator; // 0x24: the owner's navigator
    CustomInterruptMap m_oCustomInterrupts; // 0x28
};

#endif
