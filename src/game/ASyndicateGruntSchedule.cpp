// Unit 0x7F0CC704-0x7F0CD198: ASyndicateGruntSchedule
// (include/game/ASyndicateGruntSchedule.h).

#include <new>
// The original's .rodata has this header's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TVector4.h"
#include "game/AAINavigator.h"
#include "game/AEnemyBehaviour.h"
#include "game/ANTWorldEntity.h"
#include "game/ASyndicateGrunt.h"
#include "game/ASyndicateGruntBehaviour.h"
#include "game/ASyndicateGruntSchedule.h"
#include "game/ASyndicateGruntData.h"

// Declared here without a size and defined at the end of the file.
extern const AAITask g_aGruntFollowTasks[];

// The two interrupt lists after the class name.
static const TINT s_aiASyndicateGruntScheduleFollowTasks[11] = {
    0x26, 0x27, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};
static const TINT s_aiASyndicateGruntScheduleKnockTasks[9] = {
    0x26, 0x27, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB,
};

TClass *ASyndicateGruntSchedule::GetClass() const { return &ms_oClass; }
TObject *ASyndicateGruntSchedule::CreateTObject() { return new ASyndicateGruntSchedule(); }
TObject *ASyndicateGruntSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASyndicateGruntSchedule(); }

ASyndicateGruntSchedule::ASyndicateGruntSchedule()
{
    AppendCustomInterruptToSchedule(0, s_aiASyndicateGruntScheduleFollowTasks, 0xB);
    AppendCustomInterruptToSchedule(1, s_aiASyndicateGruntScheduleFollowTasks, 0xB);
    AppendCustomInterruptToSchedule(0xD, s_aiASyndicateGruntScheduleFollowTasks, 0xB);
    AppendCustomInterruptToSchedule(0xE, s_aiASyndicateGruntScheduleFollowTasks, 0xB);
}

void ASyndicateGruntSchedule::InitialiseClass()
{
    static const AAITask s_aASyndicateGruntScheduleFleeTasks[5] = {
        {0x38, 0.0f}, {0x39, 2.0f}, {0x3A, 0.0f}, {0x21, 0.0f}, {0x0F, 1.0f},
    };
    static const AAITask s_aASyndicateGruntScheduleShockTasks[4] = {
        {0x1A, 2.0f}, {0x21, 0.0f}, {0x3B, 1.47f}, {0x1F, 0.0f},
    };
    static const AAITask s_aASyndicateGruntScheduleSparkTasks[4] = {
        {0x1A, 2.0f}, {0x21, 0.0f}, {0x3C, 2.0f}, {0x1F, 0.0f},
    };
    static const AAITask s_aASyndicateGruntScheduleRecoilTasks[2] = {
        {7, 0.0f}, {9, 0.2f},
    };
    static const AAITask s_aASyndicateGruntScheduleKnockDownTasks[2] = {
        {7, 0.0f}, {0xB, 1.0f},
    };

    const void *pList = s_aiASyndicateGruntScheduleFollowTasks;
    g_oSyndicateGruntSchedules.m_iFirstId = 0x22;
    g_oSyndicateGruntSchedules.Get(0x22)->SetSchedule(0x22, g_aGruntFollowTasks, 1, pList, 0xB, "GruntSchedule_FollowMobSequence");
    g_oSyndicateGruntSchedules.Get(0x23)->SetSchedule(0x23, s_aASyndicateGruntScheduleFleeTasks, 5, pList, 0xB, "GruntSchedule_FleeSequence");
    g_oSyndicateGruntSchedules.Get(0x24)->SetSchedule(0x24, s_aASyndicateGruntScheduleShockTasks, 4, pList, 0xB, "GruntSchedule_ShockSequence");
    g_oSyndicateGruntSchedules.Get(0x25)->SetSchedule(0x25, s_aASyndicateGruntScheduleSparkTasks, 4, pList, 0xB, "GruntSchedule_SparkSequence");
    const void *pKnockList = s_aiASyndicateGruntScheduleKnockTasks;
    g_oSyndicateGruntSchedules.Get(0x26)->SetSchedule(0x26, s_aASyndicateGruntScheduleRecoilTasks, 2, pKnockList, 9, "GruntSchedule_Recoil");
    g_oSyndicateGruntSchedules.Get(0x27)->SetSchedule(0x27, s_aASyndicateGruntScheduleKnockDownTasks, 2, pKnockList, 9, "GruntSchedule_KnockDown");
}

void ASyndicateGruntSchedule::DeinitialiseClass() {}

TBOOL ASyndicateGruntSchedule::StartTask(TINT a_iTask)
{
    m_pManager->m_fTaskTime = 0.0f;
    switch (a_iTask) {
    case 0x38:
        if (!IsEnemyInMeleeRange()) {
            TVector4 oPoint;
            ((ASyndicateGruntBehaviour *)m_pBehaviour)->GetRetreatPosition(&oPoint, 0);
            if (!m_pNavigator->BuildPath(oPoint, TNULL, 0.01f, 0)) {
                m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x38);
                ((ASyndicateGrunt *)((TUINT8 *)m_pOwner - 0x10))->m_iWantsRetreat = 1;
                return TTRUE;
            }
        }
        break;
    case 0x39: {
        TBOOL bResult = AEnemySchedule::StartTask(5);
        if (bResult == TTRUE)
            m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x39);
        return bResult;
    }
    case 0x3A:
        static_cast<ASyndicateGrunt *>(m_pOwner)->m_iWantsRetreat = 0;
        return TTRUE;
    case 0x3B:
    case 0x3C:
        m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iTask);
        return TTRUE;
    default:
        return AEnemySchedule::StartTask(a_iTask);
    }
    return TFALSE;
}

void ASyndicateGruntSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 0x38:
    case 0x3A:
        OnTaskFinished(a_iTask, TFALSE);
        break;
    case 0x9:
    case 0x3C:
        if (IsTaskTimeUp())
            OnTaskFinished(a_iTask, TFALSE);
        else
            ((AEnemyBehaviour *)m_pBehaviour)->FaceSelectedEnemy(0);
        break;
    case 0x3B: {
        ANTWorldEntity *pEntity = m_pOwner;
        if (pEntity->GetState() != 0x21 || (m_pOwner->m_ucEntityBits & 1))
            OnTaskFinished(0x3B, TFALSE);
        break;
    }
    case 0x39:
        if (IsTaskTimeUp())
            OnTaskFinished(a_iTask, TFALSE);
        // Fall through: both tasks hand the delta time to the base class.
    case 0x37:
        AAISchedule::UpdateMoveTask(a_fDeltaTime);
        break;
    case 0xF: {
        TFLOAT fDistance = ((AEnemyBehaviour *)m_pBehaviour)->GetSelectedEnemyDistanceSq();
        TFLOAT fRange = g_pGruntData->m_pRanges->m_oGruntClose.m_fPreferredMax;
        TBOOL bInRange = TFALSE;
        if (fDistance <= fRange * fRange)
            bInRange = fDistance >= 0.0f;
        if (bInRange || (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit()))
            OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
        break;
    }
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
        break;
    }
}

void ASyndicateGruntSchedule::OnTaskFailed(TINT a_iTask)
{
    if (a_iTask == 0x38)
        m_pOwner->SetState(2, -1.0f);
    AEnemySchedule::OnTaskFailed(a_iTask);
}

TBOOL ASyndicateGruntSchedule::IsEnemyInMeleeRange()
{
    ASyndicateGruntData *pData = g_pGruntData;
    TFLOAT fRadius = pData->m_pTuning->m_fMeleeRange;
    TVector4 oPoint;
    if (m_pBehaviour->GetEnemyPosition(&oPoint)) {
        ANTWorldEntity *pEntity = m_pOwner;
        TFLOAT fDx = oPoint.x - pEntity->m_vTranslation.x;
        TFLOAT fDz = oPoint.z - pEntity->m_vTranslation.z;
        return (fDx * fDx + fDz * fDz) >= fRadius * fRadius;
    }
    return TTRUE;
}

TFLOAT ASyndicateGruntSchedule::GetAttackWaitTime()
{
    ASyndicateGrunt *pGrunt = (ASyndicateGrunt *)((TUINT8 *)m_pOwner - 0x10);
    ANTCharEntity *pChar = (ANTCharEntity *)m_pOwner;
    switch (pGrunt->m_iGruntType) {
    case 0:
        switch (pChar->m_iWeapon) {
        case 6:
            return g_pGruntData->m_pWaitTimes->m_fGruntFar;
        case 7:
            return g_pGruntData->m_pWaitTimes->m_fGruntClose;
        default:
            return 0.5f;
        }
    case 1:
        switch (pChar->m_iWeapon) {
        case 6:
            return g_pGruntData->m_pWaitTimes->m_fBomberFar;
        case 7:
            return g_pGruntData->m_pWaitTimes->m_fGruntClose;
        default:
            return 0.5f;
        }
    case 2:
        switch (pChar->m_iWeapon) {
        case 6:
            return g_pGruntData->m_pWaitTimes->m_fGruntFar;
        case 7:
            return g_pGruntData->m_pWaitTimes->m_fMeleeClose;
        default:
            return 0.5f;
        }
    default:
        return 0.5f;
    }
}

void *ASyndicateGruntSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oSyndicateGruntSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oSyndicateGruntSchedules.m_iFirstId + 6);
    if (bInRange)
        return g_oSyndicateGruntSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT ASyndicateGruntSchedule::StrippedNegOne() { return -1.0f; }

AAIScheduleTable<6> g_oSyndicateGruntSchedules;

TClass ASyndicateGruntSchedule::ms_oClass("ASyndicateGruntSchedule", &AEnemySchedule::ms_oClass,
                                          ASyndicateGruntSchedule::CreateTObject,
                                          ASyndicateGruntSchedule::CreateTObjectInPlace,
                                          ASyndicateGruntSchedule::InitialiseClass,
                                          ASyndicateGruntSchedule::DeinitialiseClass,
                                          0x10000, sizeof(ASyndicateGruntSchedule), 4);

// Declared at the top without a size: the code loads their full address.
extern const AAITask g_aGruntFollowTasks[1] = { {0x37, 1.5f} };
