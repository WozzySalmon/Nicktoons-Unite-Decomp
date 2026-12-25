// Unit 0x7F1125A0-0x7F11399C (was game/ACrockerSchedule.cpp):
// ACrockerSchedule (include/game/ACrockerSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its "[ERROR]"
// message after "bad_alloc", so the file includes the header that emits it.
#include "toshi/TRenderName.h"
#include "game/ACrockerSchedule.h"
#include "game/AAIBehaviour.h"
#include "game/ACrockerBehaviour.h"
#include "game/ACrocker.h"

// The task table at 0x80197ECC is built by another unit; these two small
// constants are defined here, as the original's sda21 accesses show.
extern const AAITask g_aCrockerPattern2Tasks[] __asm__("g_aCrockerPattern2Tasks");
extern const TINT g_aiCrockerSpawnInterrupts[2] __asm__("g_aiCrockerSpawnInterrupts");
extern const TINT g_aiCrockerRecoilInterrupts[1] __asm__("g_aiCrockerRecoilInterrupts");

// The 13 interrupt ids the constructor registers (lbl_8007133C).
static const TINT s_aCrockerInterruptTasks[13] = {
    0x90, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D,
};

TClass *ACrockerSchedule::GetClass() const { return &ms_oClass; }
TObject *ACrockerSchedule::CreateTObject() { return new ACrockerSchedule(); }
TObject *ACrockerSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrockerSchedule(); }

void ACrockerSchedule::InitialiseClass()
{
    // The task tables of the fourteen schedules, in .rodata order.
    static const AAITask s_aCrockerFallTasks[5] = {
        {0x9A, 0.0f}, {0x9B, 1.0f}, {0xA4, 0.0f}, {0xA5, 0.0f}, {0xA6, 4.0f},
    };
    static const AAITask s_aCrockerFallTasks2[3] = {
        {0xA4, 0.0f}, {0xA5, 0.0f}, {0xA6, 4.0f},
    };
    static const AAITask s_aCrockerSpawnTasks[2] = {
        {0x9D, 0.0f}, {0xA2, 2.0f},
    };
    static const AAITask s_aCrockerPattern3Tasks[2] = {
        {0x9D, 0.0f}, {0xA0, 2.0f},
    };
    static const AAITask s_aCrockerPattern1Tasks[8] = {
        {0xA4, 0.0f}, {0xA7, 0.0f}, {0xA9, 0.0f}, {0xA7, 0.0f},
        {0xA2, 2.0f}, {0xA9, 0.0f}, {0xA8, 0.0f}, {0x9E, 0.0f},
    };
    static const AAITask s_aCrockerStage1Tasks[8] = {
        {0xA4, 0.0f}, {0xA7, 0.0f}, {0xA2, 2.0f}, {0xA9, 0.0f},
        {0xA7, 0.0f}, {0xA2, 2.0f}, {0xA9, 0.0f}, {0xA8, 0.0f},
    };
    static const AAITask s_aCrockerRecoilTasks[2] = {
        {7, 0.0f}, {9, 1.0f},
    };
    static const AAITask s_aCrockerStage1Tasks2[2] = {
        {0x9D, 0.0f}, {0xA0, 2.0f},
    };
    static const AAITask s_aCrockerStage1Tasks3[6] = {
        {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0xA0, 2.0f},
        {0x9D, 0.0f}, {0x9F, 3.0f},
    };
    static const AAITask s_aCrockerStage2Tasks[6] = {
        {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0xA0, 2.0f},
        {0x9D, 0.0f}, {0xA1, 2.0f},
    };
    static const AAITask s_aCrockerStage2Tasks2[12] = {
        {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0xA0, 2.0f},
        {0x9D, 0.0f}, {0x9F, 3.0f}, {0x9D, 0.0f}, {0xA0, 2.0f},
        {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0xA1, 2.0f},
    };
    static const AAITask s_aCrockerStage3Tasks[8] = {
        {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0xA0, 2.0f},
        {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0x9F, 3.0f},
    };
    static const AAITask s_aCrockerStage3Tasks2[2] = {
        {0x9D, 0.0f}, {0xA0, 2.0f},
    };

    const char *pszFall = "Crocker_Fall";
    g_oUnkCrockerScheduleTable.m_iFirstId = 0x90;
    g_oUnkCrockerScheduleTable.Get(0x90)->SetSchedule(0x90, s_aCrockerFallTasks, 5, TNULL, 0, pszFall);
    g_oUnkCrockerScheduleTable.Get(0x91)->SetSchedule(0x91, s_aCrockerFallTasks2, 3, TNULL, 0, pszFall);
    g_oUnkCrockerScheduleTable.Get(0x92)->SetSchedule(0x92, s_aCrockerSpawnTasks, 2, g_aiCrockerSpawnInterrupts, 2, "Crocker_SpawnGrunts");
    const char *pszPattern1 = "Crocker_Pattern1";
    g_oUnkCrockerScheduleTable.Get(0x93)->SetSchedule(0x93, s_aCrockerPattern1Tasks, 8, g_aiCrockerSpawnInterrupts, 2, pszPattern1);
    g_oUnkCrockerScheduleTable.Get(0x94)->SetSchedule(0x94, s_aCrockerPattern3Tasks, 2, g_aiCrockerSpawnInterrupts, 2, pszPattern1);
    g_oUnkCrockerScheduleTable.Get(0x95)->SetSchedule(0x95, g_aCrockerPattern2Tasks, 1, TNULL, 0, "Crocker_Pattern2");
    g_oUnkCrockerScheduleTable.Get(0x96)->SetSchedule(0x96, s_aCrockerStage1Tasks, 8, TNULL, 0, "Crocker_Pattern3");
    g_oUnkCrockerScheduleTable.Get(0x97)->SetSchedule(0x97, s_aCrockerRecoilTasks, 2, g_aiCrockerRecoilInterrupts, 1, "Crocker_Recoil");
    g_oUnkCrockerScheduleTable.Get(0x98)->SetSchedule(0x98, s_aCrockerStage1Tasks2, 2, g_aiCrockerSpawnInterrupts, 2, "Crocker_Stage1PatternA");
    g_oUnkCrockerScheduleTable.Get(0x99)->SetSchedule(0x99, s_aCrockerStage1Tasks3, 6, g_aiCrockerSpawnInterrupts, 2, "Crocker_Stage1PatternB");
    g_oUnkCrockerScheduleTable.Get(0x9A)->SetSchedule(0x9A, s_aCrockerStage2Tasks, 6, g_aiCrockerSpawnInterrupts, 2, "Crocker_Stage2PatternA");
    g_oUnkCrockerScheduleTable.Get(0x9B)->SetSchedule(0x9B, s_aCrockerStage2Tasks2, 12, g_aiCrockerSpawnInterrupts, 2, "Crocker_Stage2PatternB");
    g_oUnkCrockerScheduleTable.Get(0x9C)->SetSchedule(0x9C, s_aCrockerStage3Tasks, 8, g_aiCrockerSpawnInterrupts, 2, "Crocker_Stage3PatternA");
    g_oUnkCrockerScheduleTable.Get(0x9D)->SetSchedule(0x9D, s_aCrockerStage3Tasks2, 2, g_aiCrockerSpawnInterrupts, 2, "Crocker_Stage3PatternB");
}

void ACrockerSchedule::DeinitialiseClass() {}

ACrockerSchedule::ACrockerSchedule()
{
    AppendCustomInterruptToSchedule(1, s_aCrockerInterruptTasks, 13);
}

ACrockerSchedule::~ACrockerSchedule() {}

void ACrockerSchedule::OnTaskFailed(TINT a_iUnk)
{
    AEnemySchedule::OnTaskFailed(a_iUnk);
}

void ACrockerSchedule::OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk)
{
    if (a_iUnk >= 0x9D && a_iUnk <= 0x9E)
        ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
    AEnemySchedule::OnTaskFinished(a_iUnk, TFALSE);
}

TBOOL ACrockerSchedule::StartTask(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x9D: {
        ACrockerBehaviour *pBehaviour = (ACrockerBehaviour *)m_pBehaviour;
        TVector4 vUnk(0.0f, 0.0f, 0.0f, 1.0f);
        pBehaviour->PickNextWaypoint(&vUnk);
        if (((ACrockerBehaviour *)m_pBehaviour)->IsAtWaypoint()) {
            OnTaskFinished(a_iUnk, TFALSE);
            return TTRUE;
        }
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iUnk))
            ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
        break;
    }
    case 0x9E: {
        ACrockerBehaviour *pBehaviour = (ACrockerBehaviour *)m_pBehaviour;
        TVector4 vUnk(0.0f, -1.0f, 0.0f, 1.0f);
        pBehaviour->PickNextWaypoint(&vUnk);
        if (((ACrockerBehaviour *)m_pBehaviour)->IsAtWaypoint()) {
            OnTaskFinished(0x9E, TFALSE);
            return TTRUE;
        }
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x9E))
            ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
        break;
    }
    case 0xA8: {
        ACrockerBehaviour *pBehaviour = (ACrockerBehaviour *)m_pBehaviour;
        TVector4 vUnk(0.0f, -1.0f, 0.0f, 1.0f);
        pBehaviour->GoToNearestWaypoint(&vUnk);
        if (((ACrockerBehaviour *)m_pBehaviour)->IsAtWaypoint()) {
            OnTaskFinished(0xA8, TFALSE);
            return TTRUE;
        }
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xA8))
            ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
        break;
    }
    case 0x9A:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x9A))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x93, -1.0f);
        break;
    case 0x9B:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x9B))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x94, -1.0f);
        break;
    case 0x9C: {
        ACrockerBehaviour *pBehaviour = (ACrockerBehaviour *)m_pBehaviour;
        TVector4 vUnk(0.0f, 0.0f, 0.0f, 1.0f);
        pBehaviour->PickNextWaypoint(&vUnk);
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x9C))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x95, -1.0f);
        break;
    }
    case 0x9F:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x9F))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x96, -1.0f);
        break;
    case 0xA0:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xA0))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x97, -1.0f);
        break;
    case 0xA1:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xA1))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x98, -1.0f);
        break;
    case 0xA2:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iUnk))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x99, -1.0f);
        break;
    case 0xA3:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xA3))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x9A, -1.0f);
        break;
    case 0xF:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xF))
            ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
        break;
    case 9:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 9))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x81, -1.0f);
        break;
    case 0xA4:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xA4))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x9B, -1.0f);
        break;
    case 0xA5:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xA5))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x9C, -1.0f);
        break;
    case 0xA6:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xA6))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x9D, -1.0f);
        break;
    case 0xA7:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iUnk))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x9E, -1.0f);
        break;
    case 0xA9:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xA9))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x9F, -1.0f);
        break;
    case 0xAA:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xAA))
            ((ANTWorldEntity *)m_pOwner)->SetState(0xA0, -1.0f);
        break;
    default:
        return AEnemySchedule::StartTask(a_iUnk);
    }
    return TTRUE;
}

void ACrockerSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    ACrocker *pBoss = (ACrocker *)((TUINT8 *)m_pOwner - 0x10);

    switch (a_iUnk) {
    case 9:
    case 0xF:
    case 0x9B:
    case 0x9C:
    case 0x9F:
    case 0xA0:
    case 0xA1:
    case 0xA2:
    case 0xA3:
    case 0xA6:
    case 0xAA:
        if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit())
            OnTaskFinished(a_iUnk, TFALSE);
        break;
    case 0x9A:
        if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit()) {
            OnTaskFinished(a_iUnk, TFALSE);
        } else {
            TFLOAT fTime = m_pManager->m_fTaskTime;
            if (fTime > GetStageHeight(pBoss))
                OnTaskFinished(a_iUnk, TFALSE);
        }
        break;
    case 0xA4:
        if (((ACrocker *)((TUINT8 *)m_pOwner - 0x10))->HasReachedHeight())
            OnTaskFinished(a_iUnk, TFALSE);
        if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit())
            OnTaskFinished(a_iUnk, TFALSE);
        break;
    case 0xA5:
        if (pBoss->IsAtRechargePoint())
            OnTaskFinished(0xA5, TFALSE);
        if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit())
            OnTaskFinished(a_iUnk, TFALSE);
        break;
    case 0xA7:
        if (pBoss->IsAtStrafeEnd())
            OnTaskFinished(0xA7, TFALSE);
        if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit())
            OnTaskFinished(a_iUnk, TFALSE);
        break;
    case 0xA9:
        if (pBoss->IsStrafeDone())
            OnTaskFinished(0xA9, TFALSE);
        if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit())
            OnTaskFinished(a_iUnk, TFALSE);
        break;
    case 0x9D:
    case 0x9E:
    case 0xA8:
        if (((ACrockerBehaviour *)m_pBehaviour)->IsAtWaypoint())
            OnTaskFinished(a_iUnk, TFALSE);
        break;
    default:
        AEnemySchedule::UpdateTask(a_iUnk, a_fDeltaTime);
        break;
    }
}

// Stand-in for a removed function whose -1.0f constant stays in the
// original's .rodata after this function's constants.
static TSTRIPPED TFLOAT StrippedNegOne() { return -1.0f; }

void *ACrockerSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = TFALSE;
    if (a_iUnk >= g_oUnkCrockerScheduleTable.m_iFirstId)
        bInRange = (a_iUnk < g_oUnkCrockerScheduleTable.m_iFirstId + 14);
    if (bInRange)
        return g_oUnkCrockerScheduleTable.Get(a_iUnk);
    return AEnemySchedule::GetScheduleData(a_iUnk);
}

void ACrockerSchedule::FailCurrentTask()
{
    OnTaskFailed(m_pManager->GetCurrentTask());
}

TBOOL ACrockerSchedule::StartSchedule(TINT a_iUnk)
{
    return AEnemySchedule::StartSchedule(a_iUnk);
}

TClass ACrockerSchedule::ms_oClass("ACrockerSchedule", &AEnemySchedule::ms_oClass,
                                    ACrockerSchedule::CreateTObject,
                                    ACrockerSchedule::CreateTObjectInPlace,
                                    ACrockerSchedule::InitialiseClass,
                                    ACrockerSchedule::DeinitialiseClass,
                                    0x10000, sizeof(ACrockerSchedule), 4);

AAIScheduleTable<14> g_oUnkCrockerScheduleTable;
