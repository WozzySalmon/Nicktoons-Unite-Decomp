// Unit 0x7F0DADD4-0x7F0DC3B4 (was game/AGhostSchedule.cpp):
// AGhostSchedule (include/game/AGhostSchedule.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TVector4.h"
#include "game/AGhostData.h"
#include "game/AGhostSchedule.h"
#include "game/AGhost.h"
#include "game/AAINavigator.h"
#include "game/AAIBehaviour.h"
#include "game/ANTCharEntity.h"
#include "game/AEnemy.h"
#include "game/AGhostBehaviour.h"
#include "game/AGhostGuard.h"
#include "game/AGhostPirateSchedule.h"
#include "game/AAnimatableObject.h"
#include "game/AParticleManager.h"
#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "game/AZombieBase.h"
#include "game/APropInteractable.h"

extern const TPString8 g_strGhostDeath;

// The schedules' task tables have external linkage and are first declared
// without a size: InitialiseClass reaches the 8-byte one (in .sdata2) with
// lis/addi, and they are written to .rodata before the code's data.
extern const AAITask s_aAGhostScheduleSwingAttackTasks[];
extern const AAITask s_aAGhostScheduleChargeAttackTasks[];
extern const AAITask s_aAGhostScheduleSideStepTasks[];
extern const AAITask s_aAGhostSchedulePossessEntityTasks[];
extern const AAITask s_aAGhostScheduleHideInPropTasks[];
extern const AAITask s_aAGhostScheduleInitExorcisedTasks[];
extern const AAITask s_aAGhostScheduleHitShieldTasks[];
extern const AAITask s_aAGhostScheduleRetreatTasks[];
extern const AAITask s_aAGhostScheduleDeathTasks[];

// Task lists (unit's own data), written out as literals.
static const TINT s_aiUnkTasksGhost[11] = {
    54, 50, 55, 56, 4, 22, 23, 16, 9, 10, 11,
};
static const TINT s_aiSideStepTasks[9] = {
    55, 56, 4, 22, 23, 16, 9, 10, 11,
};
static const TINT s_aiHitShieldTasks[10] = {
    50, 55, 56, 4, 22, 23, 16, 9, 10, 11,
};
static const TINT s_iGhostTask = 56;
static const TINT s_iInitExorcisedTask = 53;

const AAITask s_aAGhostScheduleSwingAttackTasks[5] = {
    {26, 3.0f}, {32, 0.0f}, {73, 0.0f}, {76, 1.1f}, {31, 0.0f},
};
const AAITask s_aAGhostScheduleChargeAttackTasks[3] = {
    {26, 3.0f}, {79, 3.33f}, {31, 0.0f},
};
const AAITask s_aAGhostScheduleSideStepTasks[2] = {
    {75, 0.0f}, {84, 0.0f},
};
const AAITask s_aAGhostSchedulePossessEntityTasks[4] = {
    {70, 0.0f}, {72, 1.2f}, {81, 0.0f}, {83, 1.17f},
};
const AAITask s_aAGhostScheduleHideInPropTasks[4] = {
    {70, 2.5f}, {72, 1.2f}, {82, 0.0f}, {83, 1.17f},
};
const AAITask s_aAGhostScheduleInitExorcisedTasks[1] = {
    {83, 1.17f},
};
const AAITask s_aAGhostScheduleHitShieldTasks[2] = {
    {7, 0.0f}, {85, 0.7f},
};
const AAITask s_aAGhostScheduleRetreatTasks[3] = {
    {7, 0.0f}, {15, 4.0f}, {34, 1.3f},
};
const AAITask s_aAGhostScheduleDeathTasks[3] = {
    {7, 0.0f}, {16, 1.21f}, {34, 1.02f},
};

TClass *AGhostSchedule::GetClass() const { return &ms_oClass; }
TObject *AGhostSchedule::CreateTObject() { return new AGhostSchedule(); }
TObject *AGhostSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostSchedule(); }

AGhostSchedule::AGhostSchedule()
{
    m_fUnk5C = 0.0f;
    m_fArriveDistanceSq = 0.0f;
    m_fUnk64 = 0.0f;
    m_iUnk58 = 0;
    m_vEnemyPosition = TVector4::VEC_ZERO;
    AppendCustomInterruptToSchedule(0, s_aiUnkTasksGhost, 0xB);
    AppendCustomInterruptToSchedule(1, s_aiUnkTasksGhost, 0xB);
    AppendCustomInterruptToSchedule(4, s_aiHitShieldTasks, 0xA);
    AppendCustomInterruptToSchedule(0xF, s_aiUnkTasksGhost, 0xB);
    AppendCustomInterruptToSchedule(0xD, s_aiUnkTasksGhost, 0xB);
    AppendCustomInterruptToSchedule(0x11, s_aiUnkTasksGhost, 0xB);
    AppendCustomInterruptToSchedule(0x13, &s_iInitExorcisedTask, 1);
    SetKnockbackInterrupts(&s_iGhostTask);
}

AGhost *AGhostSchedule::GetGhost()
{
    // The enemy is 0x10 before its ANTCharEntity part (AEnemy's list-node base).
    return (AGhost *)((TUINT8 *)m_pOwner - 0x10);
}

AAIBehaviour *AGhostSchedule::GetBehaviour()
{
    return m_pBehaviour;
}

void AGhostSchedule::InitialiseClass()
{
    const void *pList = s_aiUnkTasksGhost;
    g_oGhostSchedules.m_iFirstId = 0x30;
    g_oGhostSchedules.Get(0x30)->SetSchedule(0x30, s_aAGhostScheduleSwingAttackTasks, 5, pList, 0xB, "GHOSTSCHEDULE_SwingAttack");
    g_oGhostSchedules.Get(0x31)->SetSchedule(0x31, s_aAGhostScheduleChargeAttackTasks, 3, pList, 0xB, "GHOSTSCHEDULE_ChargeAttack");
    g_oGhostSchedules.Get(0x32)->SetSchedule(0x32, s_aAGhostScheduleSideStepTasks, 2, s_aiSideStepTasks, 9, "GHOSTSCHEDULE_SideStep");
    g_oGhostSchedules.Get(0x33)->SetSchedule(0x33, s_aAGhostSchedulePossessEntityTasks, 4, pList, 0xB, "GHOSTSCHEDULE_PossessEntity");
    g_oGhostSchedules.Get(0x34)->SetSchedule(0x34, s_aAGhostScheduleHideInPropTasks, 4, pList, 0xB, "GHOSTSCHEDULE_HideInProp");
    g_oGhostSchedules.Get(0x35)->SetSchedule(0x35, s_aAGhostScheduleInitExorcisedTasks, 1, pList, 0xB, "GHOSTSCHEDULE_InitExorcised");
    g_oGhostSchedules.Get(0x36)->SetSchedule(0x36, s_aAGhostScheduleHitShieldTasks, 2, s_aiHitShieldTasks, 0xA, "GHOSTSCHEDULE_HitShield");
    g_oGhostSchedules.Get(0x37)->SetSchedule(0x37, s_aAGhostScheduleRetreatTasks, 3, TNULL, 0, "GHOSTSCHEDULE_Retreat");
    g_oGhostSchedules.Get(0x38)->SetSchedule(0x38, s_aAGhostScheduleDeathTasks, 3, TNULL, 0, "GHOSTSCHEDULE_Death");
}

void AGhostSchedule::DeinitialiseClass() {}

TBOOL AGhostSchedule::StartTask(TINT a_iTask)
{
    m_pManager->m_fTaskTime = 0.0f;
    switch (a_iTask) {
    case 0x4C:
        if (static_cast<AGhostBehaviour *>(GetBehaviour())->IsWithinAttackRange(1.0f, TNULL)) {
            static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor->StopImmediate();
            return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iTask);
        }
        return TFALSE;
    case 0x4D: {
        m_vEnemyPosition = TVector4::VEC_ZERO;
        m_pBehaviour->GetEnemyPosition(&m_vEnemyPosition);
        TVector4 vDirection = m_vEnemyPosition - static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation;
        vDirection.NormaliseXZ();
        return !m_pNavigator->FaceDirection(vDirection);
    }
    case 0x4F:
        GetGhost()->SetFloating(1);
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x4F);
    case 0x46: {
        if (static_cast<AGhostBehaviour *>(GetBehaviour())
                ->IsWithinAttackRange(1.0f, (ANTWorldEntity *)static_cast<AGhostBehaviour *>(GetBehaviour())->m_pPossessTarget)) {
            OnTaskFinished(0x46, TFALSE);
            return TTRUE;
        }
        TVector4 vPoint;
        if (static_cast<AGhostBehaviour *>(GetBehaviour())
                ->FindPointAroundTarget(&vPoint, -1.0f, -1,
                              (ANTWorldEntity *)static_cast<AGhostBehaviour *>(GetBehaviour())->m_pPossessTarget, TTRUE, TTRUE,
                              TTRUE))
            return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x46);
        return TFALSE;
    }
    case 0x47:
        return AEnemySchedule::StartTask(4);
    case 0x48: {
        AZombieBase *pTarget = (AZombieBase *)static_cast<AGhostBehaviour *>(GetBehaviour())->m_pPossessTarget;
        if (static_cast<AGhostBehaviour *>(GetBehaviour())->IsWithinAttackRange(1.0f, pTarget)) {
            if (static_cast<AGhostBehaviour *>(GetBehaviour())->m_iPursuitState == 0) {
                if (pTarget->IsPossessed())
                    return TFALSE;
                static_cast<AMotorComponent *>(pTarget->m_oComponents.m_pMotor)->SetMovementLocked(1);
            }
            TFLOAT fDistance =
                TVector4::Distance(pTarget->m_vTranslation, static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation);
            static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor->SetMaxSpeed(fDistance / 1.2f);
            GetGhost()->SetGhostState(2);
            if (!m_pNavigator->BuildPath(pTarget->m_vTranslation, TNULL, 0.01f, TNULL)) {
                GetBehaviour()->HandleTaskStart(m_pManager->GetSchedule(), a_iTask);
                return TTRUE;
            }
        }
        return TFALSE;
    }
    case 0x49:
    case 0x4A:
    case 0x4B:
        return TTRUE;
    case 0x51:
        GetGhost()->SetGhostState(5);
        return TTRUE;
    case 0x52:
        GetGhost()->SetGhostState(6);
        if (static_cast<AGhostBehaviour *>(GetBehaviour())->m_iPursuitState == 1)
            ((APropInteractable *)static_cast<AGhostBehaviour *>(GetBehaviour())->m_pPossessTarget)->SetGhost(GetGhost());
        return TTRUE;
    case 0x53:
        static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor->Push(GetGhost()->m_vPushDirection, 0.5f, -15.0f);
        GetGhost()->Unk7F0D9464(0);
        GetGhost()->SetGhostState(0);
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iTask);
    case 0x54: {
        TVector4 vGoal = static_cast<AGhostBehaviour *>(GetBehaviour())->FindDashPosition();
        TVector4 vFacing = GetGhost()->GetFacing();
        return !m_pNavigator->BuildPath(vGoal, TNULL, 0.01f, &vFacing);
    }
    case 0x55:
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x55);
    }
    return AEnemySchedule::StartTask(a_iTask);
}

void AGhostSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 0x0F:
        if (m_pBehaviour->m_oFlags1C.IsSet(4)) {
            if (m_pBehaviour->GetSelectedEnemy() == TNULL || m_pBehaviour->GetPathNode() != TNULL)
                OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
        }
    case 9:
    case 0x4C:
    case 0x53:
    case 0x55:
        if (IsTaskTimeUp())
            OnTaskFinished(a_iTask, TFALSE);
        return;
    case 0x4F:
        switch (GetGhost()->m_iFloatStep) {
        case -1:
            OnTaskFailed(0x4F);
            return;
        case 0:
            static_cast<AGhostBehaviour *>(m_pBehaviour)->FaceSelectedEnemy(0);
            return;
        case 1:
        case 2:
            if (IsTaskTimeUp())
                OnTaskFinished(a_iTask, TFALSE);
            return;
        }
        return;
    case 0x54:
        static_cast<AGhostBehaviour *>(GetBehaviour())->FaceSelectedEnemy(0);
        UpdateMoveTask(a_fDeltaTime);
        return;
    case 0x46: {
        ANTWorldEntity *pTarget = (ANTWorldEntity *)static_cast<AGhostBehaviour *>(GetBehaviour())->m_pPossessTarget;
        if (pTarget == TNULL)
            OnTaskFailed(0x46);
        if ((IsTaskTimeUp() && static_cast<AGhostBehaviour *>(GetBehaviour())->IsWithinAttackRange(1.0f, pTarget)) ||
            static_cast<AGhostBehaviour *>(GetBehaviour())->IsWithinAttackRange(0.55f, pTarget))
            OnTaskFinished(a_iTask, TFALSE);
        else
            UpdateMoveTask(a_fDeltaTime);
        return;
    }
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4D:
        OnTaskFinished(a_iTask, TFALSE);
        return;
    case 0x51:
    case 0x52:
        if (static_cast<AGhostBehaviour *>(GetBehaviour())->m_pPossessTarget == TNULL)
            OnTaskFinished(a_iTask, TFALSE);
        return;
    case 0x48:
        if (static_cast<AGhostBehaviour *>(GetBehaviour())->m_pPossessTarget == TNULL ||
            ((ANTWorldEntity *)static_cast<AGhostBehaviour *>(GetBehaviour())->m_pPossessTarget)->IsVisible() == 0) {
            OnTaskFailed(0x48);
            return;
        }
        if (static_cast<AGhostBehaviour *>(GetBehaviour())->m_iPursuitState == 0 &&
            ((AZombieBase *)static_cast<AGhostBehaviour *>(GetBehaviour())->m_pPossessTarget)->IsPossessed()) {
            OnTaskFailed(a_iTask);
            return;
        }
        if (IsTaskTimeUp()) {
            OnTaskFinished(a_iTask, TFALSE);
            return;
        }
        if (m_pManager->m_fTaskTime > 0.5f)
            GetGhost()->UpdateDeathFade(m_pManager->m_fTaskTime - 0.5f, m_pManager->GetTaskTimeLimit() - 0.4f);
        UpdateMoveTask(a_fDeltaTime);
        return;
    case 0x47: {
        TVector4 vTarget = ((ANTWorldEntity *)static_cast<AGhostBehaviour *>(GetBehaviour())->m_pPossessTarget)->m_vTranslation;
        if (TVector4::DistanceSqXZ(vTarget, static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation) <= m_fArriveDistanceSq)
            OnTaskFinished(0x47, TFALSE);
        else
            AEnemySchedule::UpdateTask(4, a_fDeltaTime);
        return;
    }
    }
    AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
}

void AGhostSchedule::OnTaskFailed(TINT a_iTask)
{
    switch (a_iTask) {
    case 0x4F:
        static_cast<AGhost *>(GetGhost())->SetFloating(0);
        static_cast<AGhost *>(GetGhost())->SetGhostState(3);
        m_vEnemyPosition = TVector4::VEC_ZERO;
        m_iUnk58 = 0;
        ((AAINavigator *)m_pNavigator)->Stop(1);
        AEnemySchedule::OnTaskFailed(0x4F);
        break;
    case 0x48:
        ((AAINavigator *)m_pNavigator)->Stop(1);
        static_cast<AGhostBehaviour *>(GetBehaviour())->CancelPossession();
        AEnemySchedule::OnTaskFailed(0x48);
        break;
    default:
        AEnemySchedule::OnTaskFailed(a_iTask);
        break;
    }
}

void AGhostSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    switch (a_iTask) {
    case 0x49:
        if (!GetGhost()->MatchTargetPhase())
            OnTaskFailed(0x49);
        break;
    case 0x4A:
        if (GetGhost()->m_iGhostState != 3)
            GetGhost()->SetGhostState(3);
        break;
    case 0x4B:
        if (GetGhost()->m_iGhostState != 0)
            GetGhost()->SetGhostState(0);
        break;
    case 0x4F:
        GetGhost()->SetFloating(0);
        GetGhost()->SetGhostState(3);
        m_vEnemyPosition = TVector4::VEC_ZERO;
        m_iUnk58 = 0;
        break;
    case 0x46: {
        TVector4 vPosition = GetGhost()->m_vTranslation;
        GetGhost()->Unk7F0D9464(1);
        break;
    }
    case 0x51:
        GetGhost()->Unk7F0D9464(0);
        break;
    case 0x52:
        GetGhost()->Unk7F0D9464(0);
        break;
    case 0x10:
        if (GetGhost()->IsA(&AGhostGuard::ms_oClass)) {
            TRef<AModelInstance> refModel = GetGhost()->m_pAnimatable->GetModelRef();
            TINT iBone = refModel->GetBone(TString8("c_tail6"));
            TMatrix44 mBone;
            refModel->GetBoneMatrix(iBone, mBone);
            AParticleManager::ms_pSingleton->StartEffect(g_strGhostDeath, mBone.GetTranslation(), TVector4::VEC_NEGY, TTRUE);
        }
        break;
    }
    AEnemySchedule::OnTaskFinished(a_iTask, a_bStartNext);
}

TINT AGhostSchedule::Unk7F0DC1C0()
{
    return 1;
}

TFLOAT AGhostSchedule::GetAttackWaitTime()
{
    TINT iState = GetGhost()->m_iWeapon;
    switch (iState) {
    case 13:
        return AGhostData::ms_pSingleton->m_pAttack->m_fUnk2C;
    case 12:
        return AGhostData::ms_pSingleton->m_pAttack->m_fUnk30;
    default:
        return 0.5f;
    }
}

void *AGhostSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oGhostSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oGhostSchedules.m_iFirstId + 9);
    if (bInRange)
        return g_oGhostSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT AGhostSchedule::StrippedNegOne() { return -1.0f; }


TClass AGhostSchedule::ms_oClass("AGhostSchedule", &AEnemySchedule::ms_oClass,
                                  AGhostSchedule::CreateTObject,
                                  AGhostSchedule::CreateTObjectInPlace,
                                  AGhostSchedule::InitialiseClass,
                                  AGhostSchedule::DeinitialiseClass,
                                  0x10000, sizeof(AGhostSchedule), 16);

AAIScheduleTable<10> g_oGhostSchedules;
