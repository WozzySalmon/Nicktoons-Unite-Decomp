// Unit 0x7F10A73C-0x7F10AF08 (to become game/APlanktonSchedule.cpp):
// APlanktonSchedule (include/game/APlanktonSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" message after "bad_alloc" (at 0x8006FDA0).
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "game/APlanktonSchedule.h"
#include "game/AEnemyBehaviour.h"
#include "game/AAnimatableObject.h"
#include "game/ANTCharEntity.h"
#include "game/APlankton.h"
#include "game/ABossData.h"
#include "game/APlayerManager.h"
#include "game/ASSeqController.h"

extern const TINT g_iPlanktonDashInterrupt = 0x8E;

static TPString8Static s_strStunned = "stunned_flinch";
extern AAIScheduleTable<5> g_oPlanktonSchedules;

TClass *APlanktonSchedule::GetClass() const { return &ms_oClass; }
TObject *APlanktonSchedule::CreateTObject() { return new APlanktonSchedule(); }
TObject *APlanktonSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APlanktonSchedule(); }

// The task pairs and interrupt list used by InitialiseClass, in emission
// order. The first table starts at an 8-byte boundary; its pairs are 8 bytes,
// so no extra alignment is needed here.
extern const AAITask s_aPlanktonBombardTasks[3] = {
    {0xB5, 3.17f}, {0x21, 0.0f}, {0xB4, 3.0f},
};
extern const AAITask s_aPlanktonLaserTasks[2] = {
    {0xB3, 1.93f}, {0x1F, 0.0f},
};
extern const AAITask s_aPlanktonDashTasks[6] = {
    {0x21, 0.0f}, {0x1F, 0.0f}, {0xB7, 0.5f}, {0xB8, 0.0f}, {0xB9, 0.33f}, {0xBA, 1.67f},
};
extern const AAITask s_aPlanktonFleeTasks[2] = {
    {0xB6, 2.33f}, {0x21, 0.0f},
};
extern const AAITask s_aPlanktonStunnedTasks[4] = {
    {7, 0.0f}, {0xBB, 2.47f}, {0x26, 0.0f}, {0x29, 2.53f},
};
void APlanktonSchedule::InitialiseClass()
{
    const void *pList = TNULL;
    g_oPlanktonSchedules.m_iFirstId = 0x8A;
    g_oPlanktonSchedules.Get(0x8A)->SetSchedule(0x8A, s_aPlanktonBombardTasks, 3, pList, 0, "PlanktonSchedule_Bombard");
    pList = TNULL;
    g_oPlanktonSchedules.Get(0x8B)->SetSchedule(0x8B, s_aPlanktonLaserTasks, 2, pList, 0, "PlanktonSchedule_Laser");
    g_oPlanktonSchedules.Get(0x8C)->SetSchedule(0x8C, s_aPlanktonDashTasks, 6, &g_iPlanktonDashInterrupt, 1, "PlanktonSchedule_Dash");
    pList = TNULL;
    g_oPlanktonSchedules.Get(0x8D)->SetSchedule(0x8D, s_aPlanktonFleeTasks, 2, pList, 0, "PlanktonSchedule_Flee");
    pList = TNULL;
    g_oPlanktonSchedules.Get(0x8E)->SetSchedule(0x8E, s_aPlanktonStunnedTasks, 4, pList, 0, "PlanktonSchedule_Stunned");
}

void APlanktonSchedule::DeinitialiseClass() {}

APlanktonSchedule::APlanktonSchedule() {}

TBOOL APlanktonSchedule::StartTask(TINT a_iTask)
{
    m_pManager->m_fTaskTime = 0.0f;
    switch (a_iTask) {
    case 0xB2:
    case 0xB3:
    case 0xB4:
    case 0xB5:
    case 0xB6:
    case 0xB7:
    case 0xB8:
    case 0xB9:
    case 0xBA:
    case 0xBB:
        return m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, a_iTask);
    case 0x21:
        // Aim at the behaviour's target, or at the singleton's pick when
        // the enemy behaviour refuses it.
        if (GetEnemyBehaviour()->FaceTarget((ANTWorldEntity *)m_pBehaviour->GetSelectedEnemy(), 0))
            return m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, 0x21);
        GetEnemyBehaviour()->FaceTarget((ANTWorldEntity *)APlayerManager::ms_pSingleton->GetFirstControlled(), 0);
        return m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, 0x21);
    }
    return AEnemySchedule::StartTask(a_iTask);
}

void APlanktonSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() == 1)
        return;
    // m_pUnk0C is the boss's ANTCharEntity part, 0x10 into the APlankton.
    switch (a_iTask) {
    case 0x28:
    case 0x29:
    case 0xB2:
    case 0xB3:
    case 0xB4:
    case 0xB7:
    case 0xBB:
        if (!IsTaskTimeUp())
            return;
        if (((ANTCharEntity *)m_pOwner)->m_pAnimatable->IsPlayingAnimation(s_strStunned.m_oString))
            return;
        OnTaskFinished(a_iTask, 0);
        break;
    case 0x26: {
        TFLOAT fLimit = m_pManager->m_fTaskTime;
        ANTCharEntity &rOwner = *(ANTCharEntity *)m_pOwner;
        APlankton &rBoss = static_cast<APlankton &>(rOwner);
        if (fLimit <= rBoss.GetMinionTime())
            return;
        if (((ANTCharEntity *)m_pOwner)->m_pAnimatable->IsPlayingAnimation(s_strStunned.m_oString))
            return;
        OnTaskFinished(0x26, 0);
        break;
    }
    case 0xB8: {
        TFLOAT fLimit = m_pManager->m_fTaskTime;
        if (fLimit <= ((ANTCharEntity *)m_pOwner)->GetChargeTime())
            return;
        OnTaskFinished(0xB8, 0);
        break;
    }
    case 0xB6:
    case 0xB9:
    case 0xBA:
        if (!IsTaskTimeUp())
            return;
        OnTaskFinished(a_iTask, 0);
        break;
    case 0xB5: {
        ANTCharEntity &rOwner = *(ANTCharEntity *)m_pOwner;
        if (static_cast<APlankton &>(rOwner).m_iMinionsStarted != 1)
            return;
        OnTaskFinished(0xB5, 0);
        break;
    }
    case 0x1F:
        GetEnemyBehaviour()->FaceSelectedEnemy(0);
        AEnemySchedule::UpdateTask(0x1F, a_fDeltaTime);
        break;
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
    }
}

TFLOAT APlanktonSchedule::GetAttackWaitTime()
{
    // m_pUnk0C is the ANTCharEntity part, 0x10 into the boss.
    switch (((APlankton *)((TUINT8 *)m_pOwner - 0x10))->m_iMoveState) {
    case 1:
        return 1.0f;
    case 2:
        return ABossData::ms_pSingleton->m_pTuning->m_fPlanktonTaskTime;
    default:
        return 0.0f;
    }
}

void APlanktonSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule)
{
    AEnemySchedule::OnTaskFinished(a_iTask, a_bEndSchedule);
}

void *APlanktonSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oPlanktonSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oPlanktonSchedules.m_iFirstId + 5);
    if (bInRange)
        return g_oPlanktonSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT APlanktonSchedule::StrippedConstant()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}

TClass APlanktonSchedule::ms_oClass("APlanktonSchedule", &AEnemySchedule::ms_oClass,
                                     APlanktonSchedule::CreateTObject,
                                     APlanktonSchedule::CreateTObjectInPlace,
                                     APlanktonSchedule::InitialiseClass,
                                     APlanktonSchedule::DeinitialiseClass,
                                     0x10000, sizeof(APlanktonSchedule), 4);

AAIScheduleTable<5> g_oPlanktonSchedules;
// The table's base id is set in InitialiseClass; its constructor runs after
// the TClass's.
