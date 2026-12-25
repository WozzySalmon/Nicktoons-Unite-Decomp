// Unit 0x7F0AE18C-0x7F0AE578 (to become game/ABikiniBottomRebelSchedule.cpp):
// ABikiniBottomRebelSchedule (include/game/ABikiniBottomRebelSchedule.h).

#include <new>
#include "game/ABikiniBottomRebelSchedule.h"
#include "game/AAIBehaviour.h"

// The value 0x7B, shared by the two custom interrupts this schedule adds.
extern const TINT g_iSaluteInterrupt = 0x7B;

// The two tasks of "BikiniBottomRebel_Salute" (id 0x7B): id 7 waits 0
// seconds, then id 0x93 waits 2 seconds.
extern const AAlignedAITask s_aSaluteTasks[2] = {
    {{7, 0.0f}}, {{0x93, 2.0f}},
};

// Defined after the TClass so its constructor runs after the class's one.
extern AAIScheduleTable<1> g_oBikiniBottomRebelSchedules;

TClass *ABikiniBottomRebelSchedule::GetClass() const { return &ms_oClass; }
TObject *ABikiniBottomRebelSchedule::CreateTObject() { return new ABikiniBottomRebelSchedule(); }
TObject *ABikiniBottomRebelSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ABikiniBottomRebelSchedule(); }

void ABikiniBottomRebelSchedule::InitialiseClass()
{
    g_oBikiniBottomRebelSchedules.m_iFirstId = 0x7B;
    g_oBikiniBottomRebelSchedules.Get(0x7B)->SetSchedule(0x7B, s_aSaluteTasks, 2, TNULL, 0, "BikiniBottomRebel_Salute");
}

void ABikiniBottomRebelSchedule::DeinitialiseClass() {}

ABikiniBottomRebelSchedule::ABikiniBottomRebelSchedule()
{
    AppendCustomInterruptToSchedule(0, &g_iSaluteInterrupt, 1);
    AppendCustomInterruptToSchedule(1, &g_iSaluteInterrupt, 1);
}

ABikiniBottomRebelSchedule::~ABikiniBottomRebelSchedule() {}

TBOOL ABikiniBottomRebelSchedule::StartTask(TINT a_iTask)
{
    if (a_iTask == 0x93) {
        AAIScheduleManager *pManager = m_pManager;
        return m_pBehaviour->HandleTaskStart(pManager->m_ppTasks != TNULL ? pManager->m_iSchedule : -1, 0x93);
    }
    return AAISchedule::StartTask(a_iTask);
}

void ABikiniBottomRebelSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    if (a_iTask == 0x93) {
        TFLOAT fUnk = (m_pManager->m_ppTasks != TNULL) ? (*m_pManager->m_ppTasks)[m_pManager->m_iTaskIndex].m_fTimeLimit : 0.0f;
        TFLOAT fZero = 0.0f;
        if (fUnk <= fZero)
            return;
        TFLOAT fTime = m_pManager->m_fTaskTime;
        TFLOAT fLimit = (m_pManager->m_ppTasks != TNULL) ? (*m_pManager->m_ppTasks)[m_pManager->m_iTaskIndex].m_fTimeLimit : fZero;
        if (fTime <= fLimit)
            return;
        OnTaskFinished(a_iTask, 0);
        return;
    }
    AAISchedule::UpdateTask(a_iTask, a_fDeltaTime);
}

void *ABikiniBottomRebelSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oBikiniBottomRebelSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oBikiniBottomRebelSchedules.m_iFirstId + 1);
    if (bInRange)
        return g_oBikiniBottomRebelSchedules.Get(a_iSchedule);
    return AAISchedule::GetScheduleData(a_iSchedule);
}

TClass ABikiniBottomRebelSchedule::ms_oClass("ABikiniBottomRebelSchedule", &AAISchedule::ms_oClass,
                                             ABikiniBottomRebelSchedule::CreateTObject,
                                             ABikiniBottomRebelSchedule::CreateTObjectInPlace,
                                             ABikiniBottomRebelSchedule::InitialiseClass,
                                             ABikiniBottomRebelSchedule::DeinitialiseClass,
                                             0x10000, sizeof(ABikiniBottomRebelSchedule), 4);

// The schedule definition table at g_oBikiniBottomRebelSchedules (one record, id 0x7B).
AAIScheduleTable<1> g_oBikiniBottomRebelSchedules;
