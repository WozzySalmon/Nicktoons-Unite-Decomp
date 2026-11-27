#ifndef TOSHI_TSCHEDULER_H
#define TOSHI_TSCHEDULER_H

#include "toshi/TTask.h"

// Toshi's scheduler (OpenBarnyard's TScheduler, without the delta time
// callback), 0x44 bytes: it keeps the tree of tasks and updates them every
// frame. The vtable pointer is at 0x40, after the data. The code is in
// src/toshi/TScheduler.cpp.
class TScheduler {
public:
    TScheduler();
    virtual ~TScheduler();

    void DestroyAllTasks();
    void Update();
    // Does nothing. The name is unknown.
    void Unk7F295DE0();

    void UpdateActiveTasks(TTask *a_pTask);
    void DestroyTaskRecurse(TTask *a_pTask);
    void DestroyDyingTasks(TTask *a_pTask);
    void DeleteTask(TTask *a_pTask);
    void DeleteTaskRecurse(TTask *a_pTask);
    // Doesn't match yet (6 instructions: GCC keeps the task's node address
    // in another register).
    void DeleteTaskAtomic(TTask *a_pTask) __asm__("fn_7F295BDC");

    TNodeTree<TTask> m_TaskTree;   // 0x0
    TFLOAT m_DeltaTime;            // 0x18
    TFLOAT m_TotalTime;            // 0x1C
    TFLOAT m_MaxDeltaTime;         // 0x20
    TUINT m_uiNumFrames;           // 0x24
    TBOOL m_UseDebugDeltaTime;     // 0x28
    TFLOAT m_DebugDeltaTime;       // 0x2C
    TFLOAT m_Unk1;                 // 0x30
    TBOOL m_Unk2;                  // 0x34
    TBOOL m_UseDebugDeltaTimeMult; // 0x38
    TFLOAT m_DebugDeltaTimeMult;   // 0x3C
    // 0x40: vtable pointer
};

#endif
