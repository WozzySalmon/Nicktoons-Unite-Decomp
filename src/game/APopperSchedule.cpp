// Unit 0x7F105A7C-0x7F106104 (was game/APopperSchedule.cpp):
// APopperSchedule (include/game/APopperSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes the header that emits them.
#include "toshi/TRenderName.h"
#include "game/APopperSchedule.h"
#include "game/AAIBehaviour.h"
#include "game/AEnemy.h"

extern AAIScheduleTable<3> g_oPopperSchedules;

// The task lists, in the original's .rodata order.
extern const AAITask s_aFastMissileTasks[3] = {
    {7, 0.0f}, {0x8e, 0.95f}, {0x0f, 2.15f},
};
extern const AAITask s_aSlowMissileTasks[3] = {
    {7, 0.0f}, {0x8f, 2.45f}, {0x0f, 2.15f},
};
extern const AAITask s_aTurnTasksPopper[2] = {
    {7, 0.0f}, {0x8d, 1.8f},
};
// The int table after the vtable and the class name.
static const TINT s_aiUnkTasksPopper[12] = {
    4, 7, 5, 4, 0x16, 0x17, 0x10, 9, 10, 11, 0x13, 0x14,
};

TClass *APopperSchedule::GetClass() const { return &ms_oClass; }
TObject *APopperSchedule::CreateTObject() { return new APopperSchedule(); }
TObject *APopperSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APopperSchedule(); }

void APopperSchedule::InitialiseClass()
{
    const void *pList = s_aiUnkTasksPopper;
    g_oPopperSchedules.m_iFirstId = 0x6c;
    g_oPopperSchedules.Get(0x6c)->SetSchedule(0x6c, s_aTurnTasksPopper, 2, pList, 12, "Popper_Turn");
    g_oPopperSchedules.Get(0x6e)->SetSchedule(0x6e, s_aSlowMissileTasks, 3, pList, 12, "Popper_SlowMissile");
    g_oPopperSchedules.Get(0x6d)->SetSchedule(0x6d, s_aFastMissileTasks, 3, pList, 12, "Popper_FastMissile");
}

void APopperSchedule::DeinitialiseClass() {}

APopperSchedule::APopperSchedule() {}

TBOOL APopperSchedule::StartTask(TINT a_iTask)
{
    switch (a_iTask) {
    case 0x8e:
        if (m_pBehaviour->HandleTaskStart(
                m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, 0x8e) == 0)
            static_cast<ANTWorldEntity *>(m_pOwner)->SetState(0x67, -1.0f);
        return TTRUE;
    case 0x8f:
        if (m_pBehaviour->HandleTaskStart(
                m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, 0x8f) == 0)
            static_cast<ANTWorldEntity *>(m_pOwner)->SetState(0x68, -1.0f);
        return TTRUE;
    case 0x8d:
        if (m_pBehaviour->HandleTaskStart(
                m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, 0x8d) == 0)
            static_cast<ANTWorldEntity *>(m_pOwner)->SetState(0x69, -1.0f);
        return TTRUE;
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE: {
        // m_pUnk0C points at the ANTCharEntity base of the owner; AEnemy is
        // 0x10 bytes before it, as in the other enemy schedules.
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
        if (pEnemy->IsKnockedDown() != 0) {
            static_cast<ANTWorldEntity *>(m_pOwner)->SetState(0x1e, -1.0f);
            return TTRUE;
        }
        return AEnemySchedule::StartTask(a_iTask);
    }
    default:
        return AEnemySchedule::StartTask(a_iTask);
    }
}

void APopperSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 0x10:
    case 0x8d:
    case 0x8e:
    case 0x8f:
        if (IsTaskTimeUp() != 0)
            OnTaskFinished(a_iTask, 0);
        return;
    case 9:
    case 0xA:
    case 0xB: {
        // m_pUnk0C points at the ANTCharEntity base of the owner; AEnemy is
        // 0x10 bytes before it, as in the other enemy schedules.
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
        if (pEnemy->IsKnockedDown() != 0) {
            if (m_pManager->m_fTaskTime > 0.67f) {
                OnTaskFinished(m_pManager->m_ppTasks != TNULL ? (*m_pManager->m_ppTasks)[m_pManager->m_iTaskIndex].m_iTask : -1, 0);
            }
        } else {
            AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
        }
        return;
    }
    case 0x29:
        OnTaskFinished(0x29, 0);
        return;
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
        return;
    }
}

void *APopperSchedule::GetScheduleData(TINT a_iSchedule)
{
    TINT iBase = g_oPopperSchedules.m_iFirstId;
    TBOOL bInRange = 0;

    if (a_iSchedule >= iBase)
        bInRange = (a_iSchedule < iBase + 3);
    if (bInRange)
        return g_oPopperSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT APopperSchedule::StrippedConstant()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}

TClass APopperSchedule::ms_oClass("APopperSchedule", &AEnemySchedule::ms_oClass,
                                  APopperSchedule::CreateTObject,
                                  APopperSchedule::CreateTObjectInPlace,
                                  APopperSchedule::InitialiseClass,
                                  APopperSchedule::DeinitialiseClass,
                                  0x10000, sizeof(APopperSchedule), 4);

AAIScheduleTable<3> g_oPopperSchedules;
