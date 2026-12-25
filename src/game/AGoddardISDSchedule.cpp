// Unit 0x7F0EB25C-0x7F0EB888 (to be game/AGoddardISDSchedule.cpp):
// AGoddardISDSchedule (include/game/AGoddardISDSchedule.h).

#include <new>
// The original's .rodata has this header's two strings after "bad_alloc",
// with no code in the unit that uses them.
#include "toshi/TRenderName.h"
#include "game/AGoddardISDSchedule.h"

// The task ids registered by the constructor and by each schedule.
static const TINT s_aiGoddardTasks[9] = {
    4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};


TClass *AGoddardISDSchedule::GetClass() const { return &ms_oClass; }
TObject *AGoddardISDSchedule::CreateTObject() { return (TObject *)new AGoddardISDSchedule(); }
TObject *AGoddardISDSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGoddardISDSchedule(); }

AGoddardISDSchedule::AGoddardISDSchedule()
{
    AppendCustomInterruptToSchedule(1, s_aiGoddardTasks, 9);
}

void AGoddardISDSchedule::InitialiseClass()
{
    static const AAITask s_aPulseTasks[4] = {
    {0x1A, 3.0f}, {0x21, 0.0f}, {0x71, 1.19f}, {0x1F, 0.0f},
};
    static const AAITask s_aBeamTasks[4] = {
    {0x1A, 3.0f}, {0x21, 0.0f}, {0x72, 2.93f}, {0x1F, 0.0f},
};
    static const AAITask s_aClawTasks[4] = {
    {0x1A, 3.0f}, {0x21, 0.0f}, {0x73, 0.87f}, {0x1F, 0.0f},
};
    static const AAITask s_aSpawnTasks[3] = {
    {7, 0.0f}, {0x74, 0.01f}, {0x75, 1.5f},
};

    const void *pList = s_aiGoddardTasks;
    g_oGoddardISDSchedules.m_iFirstId = 0x4A;
    g_oGoddardISDSchedules.Get(0x4B)->SetSchedule(0x4B, s_aPulseTasks, 4, pList, 9, "GoddardISD_PulseAttack");
    g_oGoddardISDSchedules.Get(0x4C)->SetSchedule(0x4C, s_aBeamTasks, 4, pList, 9, "GoddardISD_BeamAttack");
    g_oGoddardISDSchedules.Get(0x4D)->SetSchedule(0x4D, s_aClawTasks, 4, pList, 9, "GoddardISD_ClawAttack");
    g_oGoddardISDSchedules.Get(0x4A)->SetSchedule(0x4A, s_aSpawnTasks, 3, pList, 9, "GoddardISD_Spawn");
}

void AGoddardISDSchedule::DeinitialiseClass() {}

TBOOL AGoddardISDSchedule::StartTask(TINT a_iTask)
{
    m_pManager->m_fTaskTime = 0.0f;
    switch (a_iTask) {
    case 0x10:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
        return m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, a_iTask);
    case 0xB:
        OnTaskFinished(0xB, 0);
        return TTRUE;
    default:
        return AEnemySchedule::StartTask(a_iTask);
    }
}

void AGoddardISDSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 0x10:
    case 0x71:
    case 0x73:
    case 0x74:
    case 0x75:
        if (IsTaskTimeUp())
            OnTaskFinished(a_iTask, 0);
        return;
    case 0x72:
        if (IsTaskTimeUp())
            OnTaskFinished(0x72, 0);
        return;
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
    }
}

void AGoddardISDSchedule::OnTaskFailed(TINT a_iTask)
{
    if (a_iTask == 0x72) {
        ANTCharEntity &oEntity = *static_cast<ANTCharEntity *>(static_cast<ANTWorldEntity *>(m_pOwner));
        static_cast<AGoddardISD &>(oEntity).StopBeam();
    }
    AEnemySchedule::OnTaskFailed(a_iTask);
}

void AGoddardISDSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    switch (a_iTask) {
    case 0x73: {
        ANTCharEntity &oEntity = *static_cast<ANTCharEntity *>(static_cast<ANTWorldEntity *>(m_pOwner));
        static_cast<AGoddardISD &>(oEntity).m_iClawActive = 0;
        break;
    }
    case 0x10: {
        AGoddardISD *pEnemy = m_pOwner
            ? static_cast<AGoddardISD *>(static_cast<ANTCharEntity *>(static_cast<ANTWorldEntity *>(m_pOwner)))
            : TNULL;
        pEnemy->NotifyRemoved();
        break;
    }
    }
    AEnemySchedule::OnTaskFinished(a_iTask, a_bStartNext);
}

TFLOAT AGoddardISDSchedule::GetAttackWaitTime()
{
    TINT iState = ((ANTCharEntity *)m_pOwner)->m_iWeapon;
    switch (iState) {
    case 0x19:
        return g_pGoddardISDData->m_pWaitTimes->m_afUnk0[0];
    case 0x17:
        return g_pGoddardISDData->m_pWaitTimes->m_afUnk0[1];
    case 0x18:
        return g_pGoddardISDData->m_pWaitTimes->m_afUnk0[2];
    default:
        return 0.5f;
    }
}

void *AGoddardISDSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oGoddardISDSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oGoddardISDSchedules.m_iFirstId + 4);
    if (bInRange)
        return g_oGoddardISDSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT AGoddardISDSchedule::StrippedNegOne() { return -1.0f; }
TFLOAT AGoddardISDSchedule::StrippedZero() { return 0.0f; }

TClass AGoddardISDSchedule::ms_oClass("AGoddardISDSchedule", &AEnemySchedule::ms_oClass,
                                       AGoddardISDSchedule::CreateTObject,
                                       AGoddardISDSchedule::CreateTObjectInPlace,
                                       AGoddardISDSchedule::InitialiseClass,
                                       AGoddardISDSchedule::DeinitialiseClass,
                                       0x10000, sizeof(AGoddardISDSchedule), 4);

AAIScheduleTable<4> g_oGoddardISDSchedules;
