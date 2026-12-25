// Unit 0x7F0DEA30-0x7F0DF328: AGhostPirateSchedule
// (include/game/AGhostPirateSchedule.h).

#include <new>
#include "game/AGhostPirateSchedule.h"
#include "game/AGhostPirate.h"
#include "toshi/TSkeleton.h"
#include "game/AGndMotorComponent.h"

extern const AAITask s_aAGhostPirateScheduleTasks[11] = {
    {0x4B, 0.0f}, {0x1A, 3.0f}, {0x21, 0.0f}, {0x56, 0.77f}, {0x4A, 0.0f},
    {0x57, 4.24f}, {0x4B, 0.0f}, {0x58, 1.2f}, {0x59, 2.5f}, {0x5A, 0.1f},
    {0x1F, 0.0f},
};

static const TINT s_aAGhostPirateScheduleIds[4] = {4, 0x16, 0x17, 0x10};

TClass *AGhostPirateSchedule::GetClass() const { return &ms_oClass; }

TObject *AGhostPirateSchedule::CreateTObject() { return new AGhostPirateSchedule(); }

TObject *AGhostPirateSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostPirateSchedule(); }

TClass AGhostPirateSchedule::ms_oClass("AGhostPirateSchedule", &AGhostSchedule::ms_oClass,
                                       AGhostPirateSchedule::CreateTObject,
                                       AGhostPirateSchedule::CreateTObjectInPlace,
                                       AGhostPirateSchedule::InitialiseClass,
                                       AGhostPirateSchedule::DeinitialiseClass, 0x10000,
                                       sizeof(AGhostPirateSchedule), 16);

static AAIScheduleTable<1> s_oAGhostPirateScheduleTable;

AGhostPirateSchedule::AGhostPirateSchedule()
{
    AppendCustomInterruptToSchedule(0, s_aAGhostPirateScheduleIds, 4);
    AppendCustomInterruptToSchedule(1, s_aAGhostPirateScheduleIds, 4);
    AppendCustomInterruptToSchedule(4, s_aAGhostPirateScheduleIds, 4);
    AppendCustomInterruptToSchedule(0xD, s_aAGhostPirateScheduleIds, 4);
    AppendCustomInterruptToSchedule(0x11, s_aAGhostPirateScheduleIds, 4);
    SetKnockbackInterrupts(s_aAGhostPirateScheduleIds);
}

void AGhostPirateSchedule::InitialiseClass()
{
    s_oAGhostPirateScheduleTable.m_iFirstId = 0x3A;
    s_oAGhostPirateScheduleTable.m_aRecords[0].SetSchedule(0x3A, s_aAGhostPirateScheduleTasks, 0xB, s_aAGhostPirateScheduleIds, 4,
                                                 "GHOSTPIRATESCHEDULE_RageAttack");
}

void AGhostPirateSchedule::DeinitialiseClass() {}

TINT AGhostPirateSchedule::StartTask(TINT a_iTask)
{
    (m_pManager)->m_fTaskTime = 0.0f;

    // The schedule is a component; its owner's AEnemy subobject is at -0x10.
    switch (a_iTask) {
    case 0x56:
    case 0x5A:
        return static_cast<AGhostPirateBehaviour *>(m_pBehaviour)->HandleTaskStart((m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1), a_iTask);
    case 0x58: {
        static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor->SetVelocity(TVector4::VEC_ZERO);
        AGndMotorComponent *pMotor = static_cast<AGndMotorComponent *>(static_cast<AMotorComponent *>(static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor));
        pMotor->m_fSpeed = pMotor->m_vVelocity.MagnitudeXZ();
        return static_cast<AGhostPirateBehaviour *>(m_pBehaviour)->HandleTaskStart((m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1), 0x58);
    }
    case 0x59:
        ((AGhostPirate *)((TUINT8 *)m_pOwner - 0x10))->SetStunned(1);
        return static_cast<AGhostPirateBehaviour *>(m_pBehaviour)->HandleTaskStart((m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1), 0x59);
    case 0x57: {
        ((AGhostPirate *)((TUINT8 *)m_pOwner - 0x10))->SetGhostly(1);
        ((AGhostPirate *)((TUINT8 *)m_pOwner - 0x10))->m_bCanRage = 1;
        static_cast<ANTCharEntity *>(m_pOwner)->m_fMoveSpeed = AGhostPirateData::ms_pSingleton->m_fRageSpeed;
        TVector4 vPoint;
        if (static_cast<AGhostPirateBehaviour *>(m_pBehaviour)->FindPointAroundTarget(&vPoint, AGhostPirateData::ms_pSingleton->m_fAroundTargetDistance, -1, 0, 1, 0, 0) != 0) {
            m_fAttackTimeLeft = GetRepathTime();
            return static_cast<AGhostPirateBehaviour *>(m_pBehaviour)->HandleTaskStart(m_pManager->GetSchedule(), a_iTask);
        }
        return 0;
    }
    case 0x2A:
        ((AGhostPirate *)((TUINT8 *)m_pOwner - 0x10))->SetGhostly(1);
        return AGhostSchedule::StartTask(0x2A);
    default:
        return AGhostSchedule::StartTask(a_iTask);
    }
}

void AGhostPirateSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    TINT iUnk = a_iTask;
    switch (iUnk) {
    case 0x56:
    case 0x58:
    case 0x59:
    case 0x5A:
        if (IsTaskTimeUp() != 0)
            OnTaskFinished(iUnk, 0);
        break;
    case 0x57: {
        if (IsTaskTimeUp() != 0) {
            OnTaskFinished(0x57, 0);
            break;
        }
        m_fAttackTimeLeft -= a_fDeltaTime;
        if (m_fAttackTimeLeft <= 0.0f) {
            m_fAttackTimeLeft = GetRepathTime();
            TVector4 vPoint;
            if (static_cast<AGhostPirateBehaviour *>(m_pBehaviour)->FindPointAroundTarget(&vPoint, AGhostPirateData::ms_pSingleton->m_fAroundTargetDistance, -1, 0, 1, 0, 0) != 0)
                static_cast<AGhostPirateBehaviour *>(m_pBehaviour)->HandleTaskStart(m_pManager->GetSchedule(), 0x57);
            else
                OnTaskFailed(0x57);
            break;
        }
        AGhostPirateBehaviour *pBehaviour = static_cast<AGhostPirateBehaviour *>(m_pBehaviour);
        if (!pBehaviour->IsInAttackRange(0xF, pBehaviour->GetSelectedEnemyDistanceSq()))
            UpdateMoveTask(a_fDeltaTime);
        break;
    }
    default:
        AGhostSchedule::UpdateTask(iUnk, a_fDeltaTime);
        break;
    }
}

TFLOAT AGhostPirateSchedule::StrippedNegOne()
{
    return -1.0f;
}

void AGhostPirateSchedule::OnTaskFailed(TINT a_iTask)
{
    switch (a_iTask) {
    case 0x57:
        OnTaskFinished(0x57, TFALSE);
        break;
    case 0x2A:
        OnTaskFinished(0x2A, TFALSE);
        break;
    case 0x59:
    default:
        AGhostSchedule::OnTaskFailed(a_iTask);
        break;
    }
}

void AGhostPirateSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    switch (a_iTask) {
    case 0x57:
        if (IsTaskTimeUp() == 0)
            return;
        static_cast<AAINavigator *>(m_pNavigator)->Stop(1);
        ((AGhostPirate *)((TUINT8 *)m_pOwner - 0x10))->SetGhostly(0);
        break;
    case 0x2A:
        ((AGhostPirate *)((TUINT8 *)m_pOwner - 0x10))->SetGhostly(0);
        break;
    case 0x59:
        ((AGhostPirate *)((TUINT8 *)m_pOwner - 0x10))->SetStunned(0);
        break;
    }
    AGhostSchedule::OnTaskFinished(a_iTask, a_bStartNext);
}

TFLOAT AGhostPirateSchedule::GetAttackWaitTime()
{
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pOwner);
    if (pEntity->m_iWeapon == 0xF)
        return AGhostPirateData::ms_pSingleton->m_fAttackWaitTime;
    return AGhostSchedule::GetAttackWaitTime();
}

void *AGhostPirateSchedule::GetScheduleData(TINT a_iSchedule)
{
    TINT iBase = s_oAGhostPirateScheduleTable.m_iFirstId;
    TBOOL bFound = a_iSchedule >= iBase && a_iSchedule < iBase + 1;
    if (bFound)
        return &s_oAGhostPirateScheduleTable.m_aRecords[a_iSchedule - iBase];
    return AGhostSchedule::GetScheduleData(a_iSchedule);
}
