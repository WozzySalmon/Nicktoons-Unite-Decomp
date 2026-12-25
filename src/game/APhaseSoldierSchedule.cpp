// Unit 0x7F0EDE60-0x7F0EE484 (was game/APhaseSoldierSchedule.cpp):
// APhaseSoldierSchedule (include/game/APhaseSoldierSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes the header that emits them.
#include "toshi/TRenderName.h"
#include "game/APhaseSoldierSchedule.h"
#include "game/APhaseSoldier.h"
#include "game/AAINavigator.h"
#include "game/AAIScheduleManager.h"
#include "game/APhaseSoldierBehaviour.h"
#include "game/APhaseSoldierData.h"
#include "toshi/TVector4.h"

// Globals built by other units.
extern AAIScheduleTable<4> g_oPhaseSoldierSchedules;

// The task tables, in the original's .rodata order. These are definitions:
// GCC writes them before the strings of InitialiseClass.
extern const AAITask s_aPhaseSoldierSummonTasks[8] = {
    {0x65, 0.0f}, {0x67, 1.82f}, {0x68, 0.0f}, {0x21, 0.0f},
    {0x64, 0.0f}, {0x69, 1.3f}, {0x6A, 2.0f}, {0x6B, 1.27f},
};
extern const AAITask s_aPhaseSoldierTeleportTasks[3] = {
    {0x65, 0.0f}, {0x67, 1.82f}, {0x68, 0.0f},
};
extern const AAITask s_aPhaseSoldierStrikeTasks[2] = {
    {0x1B, 0.0f}, {0x5, 2.0f},
};
extern const AAITask s_aPhaseSoldierThirdTasks[3] = {
    {0x1A, 5.0f}, {0x21, 0.0f}, {0x66, 0.67f},
};
// Named objects holding the three schedule names, so GCC loads each with
// one lis/addi pair and reuses the register for the fourth schedule.
// The int table after the vtable and the class name.
static const TINT s_aiUnkTasksPS[11] = {
    4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 5, 6, 7, 0,
};

TClass *APhaseSoldierSchedule::GetClass() const { return &ms_oClass; }
TObject *APhaseSoldierSchedule::CreateTObject() { return new APhaseSoldierSchedule(); }
TObject *APhaseSoldierSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APhaseSoldierSchedule(); }

APhaseSoldierSchedule::APhaseSoldierSchedule()
{
    AppendCustomInterruptToSchedule(1, s_aiUnkTasksPS, 10);
    SetKnockbackInterrupts(s_aiUnkTasksPS);
}

APhaseSoldier *APhaseSoldierSchedule::GetSoldier()
{
    return (APhaseSoldier *)((TUINT8 *)m_pOwner - 0x10);
}

APhaseSoldierBehaviour *APhaseSoldierSchedule::GetSoldierBehaviour()
{
    return static_cast<APhaseSoldierBehaviour *>(m_pBehaviour);
}

void APhaseSoldierSchedule::InitialiseClass()
{
    const void *pList = s_aiUnkTasksPS;
    g_oPhaseSoldierSchedules.m_iFirstId = 0x45;
    const char *pName = "PSOLDIERSCHEDULE_Summon";
    g_oPhaseSoldierSchedules.Get(0x45)->SetSchedule(0x45, s_aPhaseSoldierSummonTasks, 8, pList, 10, pName);
    g_oPhaseSoldierSchedules.Get(0x46)->SetSchedule(0x46, s_aPhaseSoldierTeleportTasks, 3, pList, 10, "PSOLDIERSCHEDULE_Teleport");
    g_oPhaseSoldierSchedules.Get(0x47)->SetSchedule(0x47, s_aPhaseSoldierThirdTasks, 3, pList, 10, "PSOLDIERSCHEDULE_Strike");
    g_oPhaseSoldierSchedules.Get(0x48)->SetSchedule(0x48, s_aPhaseSoldierStrikeTasks, 2, pList, 10, pName);
}

void APhaseSoldierSchedule::DeinitialiseClass() {}

TBOOL APhaseSoldierSchedule::StartTask(TINT a_iTask)
{
    m_pManager->m_fTaskTime = 0.0f;
    switch (a_iTask) {
    case 0x68: {
        TVector4 vec;
        APhaseSoldierBehaviour::GetTeleportPosition(&vec, GetSoldierBehaviour());
        TVector4 *pVec = &vec;
        if (TVector4::VEC_ZERO.IsEqual(*pVec) != 1) {
            GetSoldier()->SetPosition(*pVec);
            GetSoldierBehaviour()->FaceSelectedEnemy(0);
            ((AAINavigator *)m_pNavigator)->Stop(1);
            return 1;
        }
        return 0;
    }
    case 0x64:
    {
        APhaseSoldier *pSoldier = (APhaseSoldier *)((TUINT8 *)m_pOwner - 0x10);
        if (pSoldier->m_iIdleMode != 3)
            pSoldier->SetIdleMode(3);
    }
        return 1;
    case 0x65:
    {
        APhaseSoldier *pSoldier = (APhaseSoldier *)((TUINT8 *)m_pOwner - 0x10);
        if (pSoldier->m_iIdleMode != 0)
            pSoldier->SetIdleMode(0);
    }
        return 1;
    case 0x66:
    case 0x67:
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x10:
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iTask);
    default:
        return AEnemySchedule::StartTask(a_iTask);
    }
}

void APhaseSoldierSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 0x66:
    case 0x67:
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x10:
        if (IsTaskTimeUp() != 0) {
            OnTaskFinished(a_iTask, 0);
            return;
        }
        return;
    case 0x68: {
        APhaseSoldierBehaviour *pUnk = GetSoldierBehaviour();
        if (pUnk->IsEnemyClose() == 0 && GetSoldierBehaviour()->m_iAttackCount <= g_pPhaseSoldierData->m_pBehaviour->m_iMaxAttacks) {
            OnTaskFailed(0x68);
            return;
        }
        OnTaskFinished(a_iTask, 0);
        return;
    }
    case 0x64:
    case 0x65:
        OnTaskFinished(a_iTask, 0);
        return;
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
        return;
    }
}

void *APhaseSoldierSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oPhaseSoldierSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oPhaseSoldierSchedules.m_iFirstId + 4);
    if (bInRange)
        return g_oPhaseSoldierSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT APhaseSoldierSchedule::StrippedConstant()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}

TClass APhaseSoldierSchedule::ms_oClass("APhaseSoldierSchedule", &AEnemySchedule::ms_oClass,
                                        APhaseSoldierSchedule::CreateTObject,
                                        APhaseSoldierSchedule::CreateTObjectInPlace,
                                        APhaseSoldierSchedule::InitialiseClass,
                                        APhaseSoldierSchedule::DeinitialiseClass,
                                        0x10000, sizeof(APhaseSoldierSchedule), 4);

AAIScheduleTable<4> g_oPhaseSoldierSchedules;
