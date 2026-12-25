// Unit 0x7F1A9868-0x7F1A9D0C: AGorillaSchedule
// (include/game/AGorillaSchedule.h).

#include <new>
#include "game/AGorillaSchedule.h"
#include "game/AAIBehaviour.h"

// A constant built by another unit: the default recoil tasks.
extern const TINT g_iGorillaRecoilInterrupt;

TClass *AGorillaSchedule::GetClass() const { return &ms_oClass; }
TObject *AGorillaSchedule::CreateTObject() { return new AGorillaSchedule(); }
TObject *AGorillaSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGorillaSchedule(); }

AGorillaSchedule::AGorillaSchedule()
{
    AppendCustomInterruptToSchedule(1, &g_iGorillaRecoilInterrupt, 1);
    AppendCustomInterruptToSchedule(0, &g_iGorillaRecoilInterrupt, 1);
}

void AGorillaSchedule::InitialiseClass()
{
    // A local static is emitted here, before the string.
    static const AAITask s_aRecoilTasks[5] = {
        {7, 0.0f}, {9, 0.8f}, {0x99, 1.67f}, {0, 0.0f}, {5, 3.0f},
    };
    g_oGorillaSchedules.m_iFirstId = 0x88;
    g_oGorillaSchedules.Get(0x88)->SetSchedule(0x88, s_aRecoilTasks, 5, &g_iGorillaRecoilInterrupt, 1, "GorillaSchedule_Recoil");
}

void AGorillaSchedule::DeinitialiseClass() {}

TBOOL AGorillaSchedule::StartTask(TINT a_iTask)
{
    TINT iId = a_iTask;
    m_pManager->m_fTaskTime = 0.0f;

    switch (iId) {
    case 4:
    case 5:
    case 9:
    case 0xF:
    case 0x99: {
        AAIBehaviour *pBehaviour = (AAIBehaviour *)m_pBehaviour;
        return pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, iId);
    }
    default:
        return AAISchedule::StartTask(iId);
    }
}

void AGorillaSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    if (a_iTask == 9 || a_iTask == 0x99) {
        if (HasTaskTimedOut()) {
            OnTaskFinished(a_iTask, 0);
            return;
        }
    } else {
        AAISchedule::UpdateTask(a_iTask, a_fDeltaTime);
    }
}

void AGorillaSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    AAISchedule::OnTaskFinished(a_iTask, a_bStartNext);
}

void AGorillaSchedule::OnTaskFailed(TINT a_iTask)
{
    AAISchedule::OnTaskFailed(a_iTask);
}

TBOOL AGorillaSchedule::HasTaskTimedOut()
{
    TBOOL bResult = 0;
    TFLOAT fValue = m_pManager->m_ppTasks ? (*m_pManager->m_ppTasks)[m_pManager->m_iTaskIndex].m_fTimeLimit : 0.0f;

    if (fValue > 0.0f) {
        TFLOAT fLimit = m_pManager->m_fTaskTime;
        TFLOAT fCurrent = m_pManager->m_ppTasks ? (*m_pManager->m_ppTasks)[m_pManager->m_iTaskIndex].m_fTimeLimit : 0.0f;
        if (fLimit > fCurrent)
            bResult = 1;
    }
    return bResult;
}

void *AGorillaSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oGorillaSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oGorillaSchedules.m_iFirstId + 1);
    if (bInRange)
        return g_oGorillaSchedules.Get(a_iSchedule);
    return AAISchedule::GetScheduleData(a_iSchedule);
}

TClass AGorillaSchedule::ms_oClass("AGorillaSchedule", &AAISchedule::ms_oClass,
                                   AGorillaSchedule::CreateTObject,
                                   AGorillaSchedule::CreateTObjectInPlace,
                                   AGorillaSchedule::InitialiseClass,
                                   AGorillaSchedule::DeinitialiseClass,
                                   0x10000, sizeof(AGorillaSchedule), 4);

AAIScheduleTable<1> g_oGorillaSchedules;
