// Unit 0x7F0FE490-0x7F0FEC20 (to be game/AMiniFleabotSchedule.cpp):
// AMiniFleabotSchedule (include/game/AMiniFleabotSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes the header that emits them.
#include "toshi/TRenderName.h"
#include "game/AMiniFleabotSchedule.h"
#include "game/AMiniFleabot.h"
#include "game/AEnemy.h"
#include "game/ARandom.h"
#include "game/AMiniFleabotData.h"

// The constants the original holds in this unit's .rodata, in emission order.
extern const AAITask s_aMiniFleabotMissileTasks[3] = {
    {7, 0.0f}, {0x86, 5.0f}, {0xF, 0.0f},
};
extern const AAITask s_aMiniFleabotMoveTasks[3] = {
    {7, 0.0f}, {0x87, 0.0f}, {0xF, 0.0f},
};
// The int table after the vtable and the class name.
static const TINT s_aiMiniFleabotTasks[10] = {
    0x64, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};

TClass *AMiniFleabotSchedule::GetClass() const { return &ms_oClass; }
TObject *AMiniFleabotSchedule::CreateTObject() { return (TObject *)new AMiniFleabotSchedule(); }
TObject *AMiniFleabotSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AMiniFleabotSchedule(); }

void AMiniFleabotSchedule::InitialiseClass()
{
    const void *pList = s_aiMiniFleabotTasks;
    g_oMiniFleabotSchedules.m_iFirstId = 0x63;
    g_oMiniFleabotSchedules.Get(0x63)->SetSchedule(0x63, s_aMiniFleabotMoveTasks, 3, pList, 10, "MiniFleabot_Missile");
    g_oMiniFleabotSchedules.Get(0x64)->SetSchedule(0x64, s_aMiniFleabotMissileTasks, 3, pList, 10, "MiniFleabot_Move");
}

void AMiniFleabotSchedule::DeinitialiseClass() {}

AMiniFleabotSchedule::AMiniFleabotSchedule()
    : m_fWaitTime(1.0f), m_iNumWaits(0)
{
}

void AMiniFleabotSchedule::OnTaskFailed(TINT a_iTask)
{
    if (a_iTask == 0x63) {
        // The owner is the enemy's entity part, 0x10 into AEnemy; a cast adds a
        // null check the original doesn't have (as in AFleabotBossSchedule).
        ((AMiniFleabot *)((TUINT8 *)m_pOwner - 0x10))->StopJumpEffect();
        return;
    }
    AEnemySchedule::OnTaskFailed(a_iTask);
}

void AMiniFleabotSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    if (a_iTask == 0x10) {
        TUINT8 *pBytes = (TUINT8 *)m_pOwner - 0x10;
        ((AEnemy *)pBytes)->NotifyRemoved();
        return;
    }
    AEnemySchedule::OnTaskFinished(a_iTask, a_bStartNext);
}

TBOOL AMiniFleabotSchedule::StartTask(TINT a_iTask)
{
    switch (a_iTask) {
    case 4:
    case 0x86: {
        ((ANTWorldEntity *)m_pOwner)->SetState(0x60, -1.0f);
        TFLOAT fMin = g_pMiniFleabotData->m_pTuning->m_fMinWait;
        TFLOAT fMax = g_pMiniFleabotData->m_pTuning->m_fMaxWait;
        TFLOAT fValue = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        TINT iCount = m_iNumWaits;
        m_fWaitTime = fValue;
        m_fWaitTime = fValue + g_pMiniFleabotData->m_pTuning->m_fExtraWait * (TFLOAT)iCount;
        m_iNumWaits = iCount + 1;
        return TTRUE;
    }
    case 0x87: {
        m_iNumWaits = 0;
        ((ANTWorldEntity *)m_pOwner)->SetState(0x65, -1.0f);
        TFLOAT fMin = g_pMiniFleabotData->m_pTuning->m_fMinWait2;
        TFLOAT fMax = g_pMiniFleabotData->m_pTuning->m_fMaxWait2;
        m_fWaitTime = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        return TTRUE;
    }
    case 0xF:
        ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
        return TTRUE;
    default:
        return AEnemySchedule::StartTask(a_iTask);
    }
}

void AMiniFleabotSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 4:
    case 0x86:
        if (((AMiniFleabot *)((TUINT8 *)m_pOwner - 0x10))->m_iJumping == 0
            && ((ANTWorldEntity *)m_pOwner)->GetState() == 0x63)
            OnTaskFinished(a_iTask, 0);
        // fall through
    case 0x87:
        if (m_pManager->m_fTaskTime > g_pMiniFleabotData->m_pTuning->m_fMissileTime)
            OnTaskFinished(a_iTask, 0);
        return;
    case 0x10:
        if (IsTaskTimeUp() != 0)
            OnTaskFinished(a_iTask, 0);
        return;
    case 0xF: {
        AAIScheduleManager *pManager = m_pManager;
        if (pManager->m_fTaskTime > m_fWaitTime) {
            OnTaskFinished(pManager->m_ppTasks != TNULL
                            ? (*pManager->m_ppTasks)[pManager->m_iTaskIndex].m_iTask : -1, 0);
        }
        return;
    }
    case 0x1E:
        if (((ANTWorldEntity *)m_pOwner)->GetState() != 0x1B)
            OnTaskFinished(a_iTask, 0);
        return;
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
    }
}

void *AMiniFleabotSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oMiniFleabotSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oMiniFleabotSchedules.m_iFirstId + 2);
    if (bInRange)
        return g_oMiniFleabotSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT AMiniFleabotSchedule::StrippedNegOne() { return -1.0f; }

TClass AMiniFleabotSchedule::ms_oClass("AMiniFleabotSchedule", &AEnemySchedule::ms_oClass,
                                       AMiniFleabotSchedule::CreateTObject,
                                       AMiniFleabotSchedule::CreateTObjectInPlace,
                                       AMiniFleabotSchedule::InitialiseClass,
                                       AMiniFleabotSchedule::DeinitialiseClass,
                                       0x10000, sizeof(AMiniFleabotSchedule), 4);

AAIScheduleTable<2> g_oMiniFleabotSchedules;
