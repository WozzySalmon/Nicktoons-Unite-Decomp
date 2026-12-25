// Unit 0x7F102A18-0x7F1031F8 (was game/AFleabotBossSchedule.cpp):
// AFleabotBossSchedule (include/game/AFleabotBossSchedule.h).

#include <new>
// TRenderName.h supplies the "[ERROR]" string the original has after
// "bad_alloc", with no code in this unit using it.
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "game/AApplication.h"
#include "game/AAIBehaviour.h"
#include "game/ASSeqState.h"
#include "game/AFleabotBoss.h"
#include "game/AFleabotBossSchedule.h"
#include "game/AGameStateController.h"

// The task lists, in the order they appear in the original's .rodata.
extern const AAITask s_aMissileTasks[2] = {
    {7, 0.0f}, {0x89, 3.0f},
};
extern const AAITask s_aJumpTasks[2] = {
    {7, 0.0f}, {0x8C, 10.0f},
};
extern const AAITask s_aRechargeTasks[2] = {
    {7, 0.0f}, {0x8A, 3.17f},
};
extern const AAITask s_aTurnTasks[2] = {
    {7, 0.0f}, {0x88, 1.0f},
};
extern const AAITask s_aSummonTasks[2] = {
    {7, 0.0f}, {0x8B, 1.0f},
};

// The two int lists after the vtable and the class name.
static const TINT s_aiScheduleTasks[12] = {
    0x66, 0x68, 0x6A, 4, 0x16, 0x17, 0x10, 9, 10, 11, 0x13, 0x14,
};
static const TINT s_aiInterruptTasks[5] = {
    0x67, 0x66, 0x6A, 0x69, 0x68,
};

// An interrupt list built by another unit.
extern const TINT g_iFleabotBossInterrupt;

TClass AFleabotBossSchedule::ms_oClass("AFleabotBossSchedule", &AEnemySchedule::ms_oClass,
                                       AFleabotBossSchedule::CreateTObject,
                                       AFleabotBossSchedule::CreateTObjectInPlace,
                                       AFleabotBossSchedule::InitialiseClass,
                                       AFleabotBossSchedule::DeinitialiseClass,
                                       0x10000, sizeof(AFleabotBossSchedule), 4);

static TPString8Static s_strL13CS2 = "L13_CS2";

TClass *AFleabotBossSchedule::GetClass() const { return &ms_oClass; }
TObject *AFleabotBossSchedule::CreateTObject() { return new AFleabotBossSchedule(); }
TObject *AFleabotBossSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFleabotBossSchedule(); }

void AFleabotBossSchedule::InitialiseClass()
{
    const void *pList = s_aiScheduleTasks;
    g_oFleabotBossSchedules.m_iFirstId = 0x66;
    g_oFleabotBossSchedules.Get(0x66)->SetSchedule(0x66, s_aTurnTasks, 2, pList, 12, "FleabotBoss_Turn");
    g_oFleabotBossSchedules.Get(0x67)->SetSchedule(0x67, s_aMissileTasks, 2, pList, 12, "FleabotBoss_Missile");
    g_oFleabotBossSchedules.Get(0x69)->SetSchedule(0x69, s_aRechargeTasks, 2, &g_iFleabotBossInterrupt, 1, "FleabotBoss_Recharge");
    g_oFleabotBossSchedules.Get(0x6A)->SetSchedule(0x6A, s_aSummonTasks, 2, pList, 12, "FleabotBoss_Summon");
    g_oFleabotBossSchedules.Get(0x68)->SetSchedule(0x68, s_aJumpTasks, 2, TNULL, 0, "FleabotBoss_Jump");
}

void AFleabotBossSchedule::DeinitialiseClass() {}

AFleabotBossSchedule::AFleabotBossSchedule()
{
    m_iSequencePushed = 0;
    AppendCustomInterruptToSchedule(0, s_aiInterruptTasks, 5);
    AppendCustomInterruptToSchedule(1, s_aiInterruptTasks, 5);
    AppendCustomInterruptToSchedule(4, &g_iFleabotBossInterrupt, 1);
}

void AFleabotBossSchedule::OnTaskFailed(TINT a_iTask)
{
    switch (a_iTask) {
    case 0x88:
    case 0x89:
    case 0x8B:
        OnTaskFinished(a_iTask, 0);
        return;
    }
    AEnemySchedule::OnTaskFailed(a_iTask);
}

void AFleabotBossSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    switch (a_iTask) {
    case 0x10: {
        // The owner is the enemy's entity part, 0x10 into AEnemy. Every cast
        // form (pointer, or reference from the dereferenced owner) adds a null
        // check the original doesn't have, so the step back is written out.
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
        pEnemy->NotifyRemoved();
        if (m_iSequencePushed == 0) {
            AGameStateController *pSingleton = AGameStateController::ms_pSingleton;
            ASSeqState *pState = new ASSeqState(*static_cast<const TString8 *>(s_strL13CS2.m_oString), 1);
            pSingleton->PushState(pState);
            m_iSequencePushed = 1;
        }
        AEnemySchedule::OnTaskFinished(a_iTask, a_bStartNext);
        return;
    }
    }
    AEnemySchedule::OnTaskFinished(a_iTask, a_bStartNext);
}

TBOOL AFleabotBossSchedule::StartTask(TINT a_iTask)
{
    switch (a_iTask) {
    case 0x88:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x64, -1.0f);
        return TTRUE;
    case 0x89:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x65, -1.0f);
        return TTRUE;
    case 0x8C:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x60, -1.0f);
        return TTRUE;
    case 0x8A:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x66, -1.0f);
        return TTRUE;
    case 0x8B:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x4E, -1.0f);
        return TTRUE;
    case 0x9:
    case 0xA:
    case 0xB:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, a_iTask))
            ((ANTWorldEntity *)m_pOwner)->SetState(3, -1.0f);
        return TTRUE;
    case 0x10:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, 0x10))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x83, -1.0f);
        return TTRUE;
    default:
        return AEnemySchedule::StartTask(a_iTask);
    }
}

void AFleabotBossSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    AFleabotBossSchedule *pThis = this;
    switch (a_iTask) {
    case 0x8C: {
        // As in OnTaskFinished: a cast adds a null check.
        AFleabotBoss *pBoss = (AFleabotBoss *)((TUINT8 *)pThis->m_pOwner - 0x10);
        if (pBoss->m_iStateAnimationPlaying == 0 && ((ANTWorldEntity *)pThis->m_pOwner)->GetState() == 0x63)
            pThis->OnTaskFinished(a_iTask, 0);
        if (pThis->IsTaskTimeUp())
            pThis->OnTaskFinished(a_iTask, 0);
        return;
    }
    case 0x10:
    case 9:
    case 0xA:
    case 0xB:
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
        if (pThis->IsTaskTimeUp())
            pThis->OnTaskFinished(a_iTask, 0);
        return;
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
    }
}

void *AFleabotBossSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oFleabotBossSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oFleabotBossSchedules.m_iFirstId + 5);
    if (bInRange)
        return g_oFleabotBossSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT AFleabotBossSchedule::StrippedNegOne()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}

// The schedule definition table at 0x801295F4 (five records, ids 0x66-0x6A).
AAIScheduleTable<5> g_oFleabotBossSchedules;
