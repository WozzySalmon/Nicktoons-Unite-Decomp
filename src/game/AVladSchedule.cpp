// Unit 0x7F0F1E5C-0x7F0F25A8 (was game/AVladSchedule.cpp): AVladSchedule
// (include/game/AVladSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x8006A758).
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "game/AApplication.h"
#include "game/ABikiniBottomRebelSchedule.h"
#include "game/AEnemy.h"
#include "game/ANTWorldEntity.h"
#include "game/ASSeqState.h"
#include "game/AVlad.h"
#include "game/AVladSchedule.h"
#include "game/AGameStateController.h"

// The task lists, in the order they appear in .rodata. A pair is 8 bytes
// (AAITask), as in ABikiniBottomRebelSchedule.
extern const AAITask s_aVladSummonTasks[2] = {
    {7, 0.0f}, {0x77, 2.67f},
};
extern const AAITask s_aVladShieldTasks[2] = {
    {7, 0.0f}, {0x78, 2.07f},
};
extern const AAITask s_aVladMissileTasks[3] = {
    {7, 0.0f}, {0x79, 3.4f}, {0x0F, 1.0f},
};
extern const AAITask s_aVladClusterTasks[3] = {
    {7, 0.0f}, {0x7A, 3.8f}, {0x0F, 1.0f},
};

// A pair of task lists from a stripped inline member: the original linker
// removed the member but left its constants in this unit's .rodata.
void AVladSchedule::StrippedTasks()
{
    static const AAITask s_aUnkTasks[2] = {
        {0x7B, 1.9f}, {0x7C, 2.9f},
    };
    (void)s_aUnkTasks;
}

extern const AAITask s_aVladTeleportTasks[3] = {
    {7, 0.0f}, {0x7B, 1.9f}, {0x7C, 2.9f},
};

// The default interrupt list at s_aiDefaultTasks, which InitialiseClass uses
// for three of the schedules. It sits between this unit's class name and its
// own table in .rodata.
static const TINT s_aiDefaultTasks[11] = {
    0x53, 0x50, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};

// The schedules to which the constructor lets schedules 0 and 1 interrupt.
static const TINT s_aiInterruptingSchedules[14] = {
    0x52, 0x51, 0x53, 0x4F, 0x50, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};


// Defined after the static objects below so that their constructors run first.
extern TPString8Static s_strL4CS2;

TClass *AVladSchedule::GetClass() const { return &ms_oClass; }
TObject *AVladSchedule::CreateTObject() { return new AVladSchedule(); }
TObject *AVladSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AVladSchedule(); }

void AVladSchedule::InitialiseClass()
{
    const TINT *pList = s_aiDefaultTasks;
    g_oVladSchedules.m_iFirstId = 0x4F;
    g_oVladSchedules.Get(0x4F)->SetSchedule(0x4F, s_aVladSummonTasks, 2, pList, 11, "Vlad_Summon");
    g_oVladSchedules.Get(0x50)->SetSchedule(0x50, s_aVladShieldTasks, 2, TNULL, 0, "Vlad_Shield");
    g_oVladSchedules.Get(0x53)->SetSchedule(0x53, s_aVladTeleportTasks, 3, &g_iVladTeleportInterrupt, 1, "Vlad_Teleport");
    g_oVladSchedules.Get(0x52)->SetSchedule(0x52, s_aVladClusterTasks, 5, pList, 11, "Vlad_Cluster");
    g_oVladSchedules.Get(0x51)->SetSchedule(0x51, s_aVladMissileTasks, 3, pList, 11, "Vlad_Missile");
}

void AVladSchedule::DeinitialiseClass() {}

AVladSchedule::AVladSchedule()
{
    AppendCustomInterruptToSchedule(0, s_aiInterruptingSchedules, 14);
    AppendCustomInterruptToSchedule(1, s_aiInterruptingSchedules, 14);
}

void AVladSchedule::OnTaskFailed(TINT a_iTask)
{
    switch (a_iTask) {
    case 0x77:
    case 0x78:
    case 0x79:
        break;
    case 0x7A:
        ((AVlad *)((TUINT8 *)m_pOwner - 0x10))->StopHelperEffect();
        break;
    }
    AEnemySchedule::OnTaskFailed(a_iTask);
}

void AVladSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    if (a_iTask == 0x10) {
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
        pEnemy->NotifyRemoved();
        AGameStateController *pSingleton = AGameStateController::ms_pSingleton;
        pSingleton->PushState(new ASSeqState(
            *(s_strL4CS2.m_oString.GetPtr()
                  ? &s_strL4CS2.m_oString.GetPtr()->m_oString : &TPString8::ms_sEmpty),
            1));
    } else {
        AEnemySchedule::OnTaskFinished(a_iTask, a_bStartNext);
    }
}

TBOOL AVladSchedule::StartTask(TINT a_iTask)
{
    switch (a_iTask) {
    case 0x77:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x4E, -1.0f);
        return TTRUE;
    case 0x78:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x53, -1.0f);
        return TTRUE;
    case 0x79:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x4F, -1.0f);
        return TTRUE;
    case 0x7A:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x50, -1.0f);
        return TTRUE;
    case 0x7B:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x51, -1.0f);
        return TTRUE;
    case 0x7C:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x52, -1.0f);
        return TTRUE;
    case 0x10:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x83, -1.0f);
        return TTRUE;
    default:
        return AEnemySchedule::StartTask(a_iTask);
    }
}

void AVladSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 0x7A: {
        AAIScheduleManager *pManager = m_pManager;
        TFLOAT fTime = pManager->m_fTaskTime;
        TFLOAT fDelta = pManager->m_ppTasks != TNULL
            ? (*pManager->m_ppTasks)[pManager->m_iTaskIndex].m_fTimeLimit : 0.0f;
        if (fTime > fDelta * ((AVlad *)((TUINT8 *)m_pOwner - 0x10))->GetAttackDelay())
            OnTaskFinished(a_iTask, 0);
    }
    // fall through
    case 0x10:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7B:
    case 0x7C:
        if (IsTaskTimeUp() != 0)
            OnTaskFinished(a_iTask, 0);
        break;
    case 9:
        if ((((ANTWorldEntity *)m_pOwner)->m_ucEntityBits & 1) || IsTaskTimeUp() != 0)
            OnTaskFinished(9, 0);
        // fall through
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
        break;
    }
}

void *AVladSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oVladSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oVladSchedules.m_iFirstId + 5);
    if (bInRange)
        return g_oVladSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT AVladSchedule::StrippedConstant()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}

TClass AVladSchedule::ms_oClass("AVladSchedule", &AEnemySchedule::ms_oClass,
                                AVladSchedule::CreateTObject,
                                AVladSchedule::CreateTObjectInPlace,
                                AVladSchedule::InitialiseClass,
                                AVladSchedule::DeinitialiseClass,
                                0x10000, sizeof(AVladSchedule), 4);

TPString8Static s_strL4CS2 = "L4_CS2";

AAIScheduleTable<5> g_oVladSchedules;
