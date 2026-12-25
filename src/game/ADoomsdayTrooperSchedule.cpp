// Unit 0x7F0D2468-0x7F0D3174 (to become game/ADoomsdayTrooperSchedule.cpp):
// ADoomsdayTrooperSchedule (include/game/ADoomsdayTrooperSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR] %s is to long..." after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/ADoomsdayTrooperSchedule.h"
#include "game/AEnemyBehaviour.h"
#include "game/ADoomsdayTrooper.h"
#include "game/AAINavigator.h"
#include "game/AGndMotorComponent.h"
#include "game/ADoomsdayTrooperData.h"
#include "game/AKnockbackInterrupts.h"

// The task tables, in the original's .rodata order.
extern const AAITask s_aADoomsdayTrooperScheduleChargeTasks[7] = {
    {0x34, 2.0f}, {0x1D, 0.0f}, {0x21, 0.0f}, {0x2C, 3.0f},
    {0x36, 0.1f}, {0x1F, 0.0f}, {0x34, 2.0f},
};
extern const AAITask s_aADoomsdayTrooperScheduleSpinTasks[4] = {
    {0x34, 2.0f}, {0x2D, 1.27f}, {0x36, 0.1f}, {0x1F, 0.0f},
};
extern const AAITask s_aADoomsdayTrooperScheduleJavelinTasks[10] = {
    {0x36, 1.0f}, {0x1A, 4.0f}, {0x2E, 1.2f}, {0x30, 0.7f}, {0x21, 0.0f},
    {0x30, 0.7f}, {0x21, 0.0f}, {0x30, 0.7f}, {0x31, 0.7f}, {0x1F, 0.7f},
};
extern const AAITask s_aADoomsdayTrooperScheduleRecoilTasks[2] = {
    {7, 0.0f}, {9, 0.53f},
};
extern const AAITask s_aADoomsdayTrooperScheduleKnockDownTasks[2] = {
    {7, 0.0f}, {0xB, 3.0f},
};
extern const AAITask s_aADoomsdayTrooperScheduleRetaliateTasks[4] = {
    {7, 0.0f}, {0x34, 2.0f}, {0x2D, 1.9f}, {0x36, 2.0f},
};
extern const AAITask s_aADoomsdayTrooperScheduleBlockTasks[4] = {
    {7, 0.0f}, {0x34, 0.5f}, {0x35, 0.0f}, {0x36, 0.7f},
};

// The two interrupt lists, after the class name in .rodata.
static const TINT s_aiADoomsdayTrooperScheduleAllInterrupts[14] = {
    5, 6, 0x1E, 0x1F, 0x20, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};
static const TINT s_aiADoomsdayTrooperScheduleCommonInterrupts[12] = {
    5, 6, 0x1E, 0x1F, 0x20, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB,
};

TClass *ADoomsdayTrooperSchedule::GetClass() const { return &ms_oClass; }
TObject *ADoomsdayTrooperSchedule::CreateTObject() { return new ADoomsdayTrooperSchedule(); }
TObject *ADoomsdayTrooperSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADoomsdayTrooperSchedule(); }

ADoomsdayTrooperSchedule::ADoomsdayTrooperSchedule()
{
    AppendCustomInterruptToSchedule(1, s_aiADoomsdayTrooperScheduleAllInterrupts, 14);
    AppendCustomInterruptToSchedule(0, s_aiADoomsdayTrooperScheduleAllInterrupts, 14);
    AppendCustomInterruptToSchedule(4, s_aiADoomsdayTrooperScheduleCommonInterrupts, 12);
    SetKnockbackInterrupts(&g_oKnockbackInterrupts);
}

void ADoomsdayTrooperSchedule::InitialiseClass()
{
    const void *pList = s_aiADoomsdayTrooperScheduleAllInterrupts;
    g_oDoomsdayTrooperSchedules.m_iFirstId = 0x19;
    g_oDoomsdayTrooperSchedules.Get(0x19)->SetSchedule(0x19, s_aADoomsdayTrooperScheduleChargeTasks, 7, pList, 14, "DoomSchedule_ChargeSequence");
    g_oDoomsdayTrooperSchedules.Get(0x1A)->SetSchedule(0x1A, s_aADoomsdayTrooperScheduleSpinTasks, 4, pList, 14, "DoomSchedule_SpinSequence");
    g_oDoomsdayTrooperSchedules.Get(0x1C)->SetSchedule(0x1C, s_aADoomsdayTrooperScheduleJavelinTasks, 10, pList, 14, "DoomSchedule_JavelinSequence");
    g_oDoomsdayTrooperSchedules.Get(0x1D)->SetSchedule(0x1D, s_aADoomsdayTrooperScheduleKnockDownTasks, 2, TNULL, 0, "DoomSchedule_KnockDown");
    g_oDoomsdayTrooperSchedules.Get(0x1E)->SetSchedule(0x1E, s_aADoomsdayTrooperScheduleRecoilTasks, 2, s_aiADoomsdayTrooperScheduleCommonInterrupts, 12, "DoomSchedule_Recoil");
    g_oDoomsdayTrooperSchedules.Get(0x1F)->SetSchedule(0x1F, s_aADoomsdayTrooperScheduleRetaliateTasks, 4, TNULL, 0, "DoomSchedule_Retaliate");
    g_oDoomsdayTrooperSchedules.Get(0x20)->SetSchedule(0x20, s_aADoomsdayTrooperScheduleBlockTasks, 4, pList, 14, "DoomSchedule_Block");
}

void ADoomsdayTrooperSchedule::DeinitialiseClass() {}

TBOOL ADoomsdayTrooperSchedule::StartTask(TINT a_iTask)
{
    m_pManager->m_fTaskTime = 0.0f;
    switch (a_iTask) {
    case 0x2C: {
        // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
        ADoomsdayTrooper *pEnemy = (ADoomsdayTrooper *)((TUINT8 *)m_pOwner - 0x10);
        pEnemy->SetDashing(1);
        (static_cast<AEnemyBehaviour *>(m_pBehaviour))->FaceSelectedEnemy(0);
        return (static_cast<AEnemyBehaviour *>(m_pBehaviour))->HandleTaskStart(m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, 0x2C);
    }
    case 0x2D:
    case 0x2E:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x35:
    case 0x36:
        return (static_cast<AEnemyBehaviour *>(m_pBehaviour))->HandleTaskStart(m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, a_iTask);
    case 0x34: {
        // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
        if (((ADoomsdayTrooper *)((TUINT8 *)m_pOwner - 0x10))->IsTrooperShieldUp() != 0) {
            m_pManager->ExpireTask();
            return TTRUE;
        }
        void *pTarget = (static_cast<AEnemyBehaviour *>(m_pBehaviour))->GetSelectedEnemy();
        if (pTarget != TNULL) {
            TFLOAT fTime = (static_cast<ANTWorldEntity *>(m_pOwner))->m_fEntityRadius + (static_cast<ANTWorldEntity *>(pTarget))->m_fEntityRadius;
            TVector4 vPoint;
            AEnemyBehaviour *pBehaviour = static_cast<AEnemyBehaviour *>(GetEnemyBehaviour());
            if (pBehaviour->FindPointAroundTarget(&vPoint, fTime, -1, 0, 1, 1, 1))
                return (static_cast<AEnemyBehaviour *>(m_pBehaviour))->HandleTaskStart(m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, 0x34);
        }
        return TFALSE;
    }
    case 0x1F:
        return AEnemySchedule::StartTask(0x1F);
    case 0x1A:
        if ((static_cast<AEnemyBehaviour *>(m_pBehaviour))->GetSelectedEnemy() != TNULL)
            return AEnemySchedule::StartTask(0x1A);
        return TFALSE;
    default:
        return AEnemySchedule::StartTask(a_iTask);
    }
}

void ADoomsdayTrooperSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 0x2C: {
        ADoomsdayTrooper *pEntity = (ADoomsdayTrooper *)((TUINT8 *)m_pOwner - 0x10);
        switch (pEntity->m_iDashStep) {
        case -1: {
            AEnemySchedule *pBase = this;
            pBase->OnTaskFailed(0x2C);
            return;
        }
        case 3:
            OnTaskFinished(0x2C, 0);
            return;
        case 0:
        default:
            if ((TUINT)((static_cast<AAINavigator *>(m_pNavigator))->GetStateUnk18() - 1) <= 1U)
                UpdateMoveTask(a_fDeltaTime);
            if (IsTaskTimeUp() != 0)
                OnTaskFinished(a_iTask, 0);
            return;
        }
    }
    case 0x2D:
        if (IsTaskTimeUp() != 0 || (static_cast<ANTWorldEntity *>(m_pOwner))->GetState() == 2)
            OnTaskFinished(0x2D, 0);
        return;
    case 0x34:
        (static_cast<AEnemyBehaviour *>(m_pBehaviour))->FaceSelectedEnemy(0);
        if (IsTaskTimeUp() != 0) {
            OnTaskFinished(0x34, 0);
            return;
        }
        if (!((static_cast<AEnemyBehaviour *>(m_pBehaviour))->GetSelectedEnemyDistanceSq() >
              g_pDoomsdayTrooperData->m_pRanges->m_fChargeMaxDistance * g_pDoomsdayTrooperData->m_pRanges->m_fChargeMaxDistance))
            (static_cast<AAINavigator *>(m_pNavigator))->Stop(1);
        if ((TUINT)((static_cast<AAINavigator *>(m_pNavigator))->GetStateUnk18() - 1) <= 1U)
            UpdateMoveTask(a_fDeltaTime);
        return;
    case 9:
    case 0x2E:
    case 0x30:
    case 0x31:
    case 0x36:
        if (IsTaskTimeUp() != 0)
            OnTaskFinished(a_iTask, 0);
        return;
    case 0x32:
        if (IsTaskTimeUp() != 0)
            OnTaskFinished(a_iTask, 0);
        return;
    case 0x33:
        if (IsTaskTimeUp() != 0) {
            OnTaskFinished(0x33, 0);
            return;
        }
        {
            // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
            ADoomsdayTrooper *pEnemy = (ADoomsdayTrooper *)((TUINT8 *)m_pOwner - 0x10);
            pEnemy->UpdateDeathFade(m_pManager->m_fTaskTime, m_pManager->GetTaskTimeLimit());
        }
        return;
    case 0x35: {
        if (((ADoomsdayTrooper *)((TUINT8 *)m_pOwner - 0x10))->HasShield() != 0)
            return;
        ANTCharEntity *pChar = (ANTCharEntity *)m_pOwner;
        ((ADoomsdayTrooper *)((TUINT8 *)pChar - 0x10))->m_iLastAttack = -1;
        pChar->m_iKnockbackKind = 0;
        ((ADoomsdayTrooper *)((TUINT8 *)m_pOwner - 0x10))->m_oStunTimer.Reset();
        OnTaskFinished(0x35, 0);
        return;
    }
    case 0x1D: {
        if ((static_cast<AEnemyBehaviour *>(m_pBehaviour))->GetSelectedEnemyDistanceSq() <=
                g_pDoomsdayTrooperData->m_pRanges->m_fChargeMaxDistance * g_pDoomsdayTrooperData->m_pRanges->m_fChargeMaxDistance ||
            IsTaskTimeUp() != 0)
            OnTaskFinished(0x1D, 0);
        return;
    }
    default:
        return AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
    }
}

void ADoomsdayTrooperSchedule::OnTaskFailed(TINT a_iTask)
{
    if (a_iTask == 0x1D) {
        (static_cast<AAINavigator *>(m_pNavigator))->Stop(1);
        OnTaskFinished(0x1D, 0);
        return;
    }
    if (a_iTask == 0x2C) {
        (static_cast<AAINavigator *>(m_pNavigator))->Stop(1);
        // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
        ((ADoomsdayTrooper *)((TUINT8 *)m_pOwner - 0x10))->SetDashing(0);
    }
    AEnemySchedule::OnTaskFailed(a_iTask);
}

void ADoomsdayTrooperSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    ADoomsdayTrooperSchedule *pThis = this;
    // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
    ADoomsdayTrooper *pEnemy = (ADoomsdayTrooper *)((TUINT8 *)m_pOwner - 0x10);
    switch (a_iTask) {
    case 0x2C: {
        ADoomsdayTrooper *pTarget = m_pOwner != TNULL ? pEnemy : TNULL;
        pTarget->SetDashing(0);
        AGndMotorComponent *pMotor = ((ANTWorldEntity *)pThis->m_pOwner)->FindComponent<AGndMotorComponent>();
        pMotor->SetGroundFriction(10.0f);
        break;
    }
    case 0x33:
        pEnemy->NotifyRemoved();
        break;
    }
    AEnemySchedule::OnTaskFinished(a_iTask, a_bStartNext);
}

TFLOAT ADoomsdayTrooperSchedule::GetAttackWaitTime()
{
    // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
    ADoomsdayTrooper *pEnemy = (ADoomsdayTrooper *)((TUINT8 *)m_pOwner - 0x10);
    switch (pEnemy->m_iWeapon) {
    case 9:
        return g_pDoomsdayTrooperData->m_pWaitTimes->m_afAttackWaits[0];
    case 8:
        return g_pDoomsdayTrooperData->m_pWaitTimes->m_afAttackWaits[2];
    case 10:
        return g_pDoomsdayTrooperData->m_pWaitTimes->m_afAttackWaits[1];
    default:
        return 0.5f;
    }
}

void *ADoomsdayTrooperSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oDoomsdayTrooperSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oDoomsdayTrooperSchedules.m_iFirstId + 8);
    if (bInRange)
        return g_oDoomsdayTrooperSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT ADoomsdayTrooperSchedule::UnkStrippedNegOne()
{
    return -1.0f;
}

inline ADoomsdayTrooperSchedule::~ADoomsdayTrooperSchedule() {}

AAIScheduleTable<8> g_oDoomsdayTrooperSchedules;

TClass ADoomsdayTrooperSchedule::ms_oClass("ADoomsdayTrooperSchedule", &AEnemySchedule::ms_oClass,
                                           ADoomsdayTrooperSchedule::CreateTObject,
                                           ADoomsdayTrooperSchedule::CreateTObjectInPlace,
                                           ADoomsdayTrooperSchedule::InitialiseClass,
                                           ADoomsdayTrooperSchedule::DeinitialiseClass,
                                           0x10000, sizeof(ADoomsdayTrooperSchedule), 4);
