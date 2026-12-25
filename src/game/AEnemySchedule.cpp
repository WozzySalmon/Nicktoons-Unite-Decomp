// Unit 0x7F0C5534-0x7F0C7748 (to become game/AEnemySchedule.cpp):
// AEnemySchedule (include/game/AEnemySchedule.h).

#include <new>
#include "game/AEnemySchedule.h"
#include "game/ARandom.h"
#include "game/AAIBehaviour.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEnemy.h"
#include "game/AAINavigator.h"
#include "game/AAnimatableObject.h"

// The schedules' allowed interrupts, shared by the constructor and the
// initialiser. The second table is used by the two stun schedules.
// File-local, so the compiler emits them at the end of the unit, after the
// inline slots' constants, as in the original's .rodata.
static const TINT s_aiAEnemyScheduleInterrupts[10] = {
    0x14, 0x15, 0x13, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB,
};
static const TINT s_aiAEnemyScheduleStunInterrupts[4] = {
    0x13, 0x10, 0x17, 0x16,
};

extern AAIScheduleTable<11> g_oAEnemyScheduleSchedules;

// The one-entry tables in .sdata2, defined after InitialiseClass in the
// original's order. The two task lists are declared without a size
// (InitialiseClass passes them with lis/addi); the spawn interrupt list is
// declared with its size (InitialiseClass reaches it through r13).
extern const AAITask s_aAEnemyScheduleSurroundIdleTasks[];
extern const AAITask s_aAEnemyScheduleLookAtEntityTasks[];
extern const TINT s_aiAEnemyScheduleSpawnInterrupts[1];

// The task lists, in the original's .rodata order.
extern const AAITask s_aAEnemyScheduleSurroundTasks[2] = {{0x1B, 0.0f}, {5, 1.0f}};
extern const AAITask s_aAEnemySchedulePatrolTasks[3] = {{1, 0.0f}, {5, 1.5f}, {0xF, 2.3f}};
extern const AAITask s_aAEnemyScheduleDeathTasks[3] = {{7, 0.0f}, {0x10, 2.5f}, {0x22, 1.5f}};
extern const AAITask s_aAEnemyScheduleSpawnTasks[2] = {{7, 0.0f}, {0x1E, 0.5f}};
extern const AAITask s_aAEnemyScheduleRetreatTasks[2] = {{0x19, 0.0f}, {4, 0.0f}};
extern const AAITask s_aAEnemyScheduleRepositionTasks[2] = {{0, 0.0f}, {5, 1.0f}};
extern const AAITask s_aAEnemyScheduleGetEntityTasks[3] = {{0x24, 0.0f}, {4, 0.0f}, {0x25, 1.63f}};
extern const AAITask s_aAEnemyScheduleFreezeTasks[2] = {{7, 0.0f}, {0x23, 0.0f}};
extern const AAITask s_aAEnemyScheduleStunnedTasks[4] = {{7, 0.0f}, {0x27, 0.0f}, {0x26, 0.0f}, {0x29, 0.0f}};

// Functions of other units.
void AAnimatableObject_KillAllAnimations(void *) __asm__("KillAllAnimations__17AAnimatableObject");

TClass *AEnemySchedule::GetClass() const { return &ms_oClass; }
TObject *AEnemySchedule::CreateTObject() { return new AEnemySchedule(); }
TObject *AEnemySchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AEnemySchedule(); }

AEnemySchedule::AEnemySchedule() : m_fTaskTime(0.0f), m_iKnockbackTask(0)
{
    AppendCustomInterruptToSchedule(0, s_aiAEnemyScheduleInterrupts, 10);
    AppendCustomInterruptToSchedule(1, s_aiAEnemyScheduleInterrupts, 10);
    AppendCustomInterruptToSchedule(3, s_aiAEnemyScheduleInterrupts, 10);
    AppendCustomInterruptToSchedule(4, s_aiAEnemyScheduleInterrupts, 10);
    AppendCustomInterruptToSchedule(9, s_aiAEnemyScheduleInterrupts, 10);
    AppendCustomInterruptToSchedule(0xA, s_aiAEnemyScheduleInterrupts, 10);
    AppendCustomInterruptToSchedule(0xB, s_aiAEnemyScheduleInterrupts, 10);
    AppendCustomInterruptToSchedule(5, s_aiAEnemyScheduleInterrupts, 10);
    AppendCustomInterruptToSchedule(6, s_aiAEnemyScheduleInterrupts, 10);
}

void AEnemySchedule::InitialiseClass()
{
    const TINT *pList = s_aiAEnemyScheduleInterrupts;
    g_oAEnemyScheduleSchedules.m_iFirstId = 0xD;
    g_oAEnemyScheduleSchedules.Get(0xD)->SetSchedule(0xD, s_aAEnemyScheduleSurroundTasks, 2, pList, 10, "EnemySchedule_Surround");
    g_oAEnemyScheduleSchedules.Get(0xE)->SetSchedule(0xE, s_aAEnemyScheduleSurroundIdleTasks, 1, pList, 10, "EnemySchedule_SurroundIdle");
    g_oAEnemyScheduleSchedules.Get(0xF)->SetSchedule(0xF, s_aAEnemySchedulePatrolTasks, 3, pList, 10, "ENEMYSCHEDULE_Patrol");
    g_oAEnemyScheduleSchedules.Get(0x11)->SetSchedule(0x11, s_aAEnemyScheduleRetreatTasks, 2, pList, 10, "EnemySchedule_Retreat");
    g_oAEnemyScheduleSchedules.Get(0x12)->SetSchedule(0x12, s_aAEnemyScheduleRepositionTasks, 2, pList, 10, "EnemySchedule_Reposition");
    g_oAEnemyScheduleSchedules.Get(0x14)->SetSchedule(0x14, s_aAEnemyScheduleGetEntityTasks, 3, pList, 10, "EnemySchedule_GetEntity");
    g_oAEnemyScheduleSchedules.Get(0x15)->SetSchedule(0x15, s_aAEnemyScheduleLookAtEntityTasks, 1, pList, 10, "EnemySchedule_LookAtEntity");
    g_oAEnemyScheduleSchedules.Get(0x10)->SetSchedule(0x10, s_aAEnemyScheduleDeathTasks, 3, TNULL, 0, "EnemySchedule_Death");
    g_oAEnemyScheduleSchedules.Get(0x13)->SetSchedule(0x13, s_aAEnemyScheduleSpawnTasks, 2, s_aiAEnemyScheduleSpawnInterrupts, 1, "EnemySchedule_Spawn");
    g_oAEnemyScheduleSchedules.Get(0x16)->SetSchedule(0x16, s_aAEnemyScheduleFreezeTasks, 2, s_aiAEnemyScheduleSpawnInterrupts, 1, "EnemySchedule_Freeze");
    g_oAEnemyScheduleSchedules.Get(0x17)->SetSchedule(0x17, s_aAEnemyScheduleStunnedTasks, 4, s_aiAEnemyScheduleStunInterrupts, 4, "EnemySchedule_Stunned");
}

extern const AAITask s_aAEnemyScheduleSurroundIdleTasks[1] = {{0x1C, 0.0f}};
extern const AAITask s_aAEnemyScheduleLookAtEntityTasks[1] = {{0x25, 1.0f}};
extern const TINT s_aiAEnemyScheduleSpawnInterrupts[1] = {0x10};

void AEnemySchedule::DeinitialiseClass() {}

void AEnemySchedule::SetKnockbackInterrupts(const void *a_pUnk)
{
    for (TINT i = 0xD; i <= 0x17; i++)
        AppendCustomInterruptToSchedule(i, (const TINT *)a_pUnk, 1);
}

void AEnemySchedule::ResetComponent()
{
    if (m_iRunning != 0)
        OnTaskFailed(m_pManager->GetCurrentTask());
    AAISchedule::ResetComponent();
}

AEnemy *AEnemySchedule::GetEnemy() const
{
    // m_pUnk0C points at the owner's ANTCharEntity base; AEnemy starts 0x10
    // bytes before it (its first base is a 0x10-byte list node).
    return (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
}

AEnemyBehaviour *AEnemySchedule::GetEnemyBehaviour()
{
    return (AEnemyBehaviour *)m_pBehaviour;
}

TBOOL AEnemySchedule::StartTask(TINT a_iUnk)
{
    m_pManager->m_fTaskTime = 0.0f;
    switch (a_iUnk) {
    case 0x10:
    case 0x1E:
    case 0x26:
    case 0x28:
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iUnk);
    case 0x27:
        if (StartKnockbackTask())
            return StartTask(m_iKnockbackTask);
        break;
    case 0x22:
        m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x22);
        return TTRUE;
    case 0x23:
        return TTRUE;
    case 0x1A: {
        if (GetEnemyBehaviour()->IsWithinAttackRange(1.0f, TNULL)) {
            OnTaskFinished(0x1A, TFALSE);
            return TTRUE;
        }
        TVector4 vPoint;
        if (GetEnemyBehaviour()->FindPointAroundTarget(&vPoint, -1.0f, -1, TNULL, TTRUE, TTRUE, TTRUE)) {
            m_fAttackTimeLeft = GetRepathTime();
            return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x1A);
        }
        TVector4 vTarget = m_pBehaviour->GetPathNodePosition();
        if (vTarget.IsEqual(TVector4::VEC_ZERO) == TTRUE)
            break;
        if (!m_pNavigator->BuildPath(vTarget, TNULL, 0.01f, TNULL)) {
            if (m_pNavigator->IsNearEndGoal(0.2f))
                m_pBehaviour->AdvancePathNode();
            return TTRUE;
        }
        TVector4 vGoal;
        TVector4 vDirection;
        m_pBehaviour->GetEnemyPosition(&vGoal);
        vDirection = vGoal - ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        vDirection.NormaliseXZ();
        vGoal = ((ANTWorldEntity *)m_pOwner)->m_vTranslation + vDirection;
        return !m_pNavigator->BuildPath(vGoal, TNULL, 0.01f, TNULL);
    }
    case 0x19: {
        TVector4 vTarget;
        if (!m_pBehaviour->GetEnemyPosition(&vTarget))
            break;
        TVector4 vOffset = m_pBehaviour->GetWanderPosition(1.5f);
        TVector4 vDirection = vTarget - ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        vDirection.NormaliseXZ();
        vDirection.y = 0.0f;
        vDirection.Multiply(3.0f);
        vDirection.Add(vOffset);
        return !m_pNavigator->BuildPath(((ANTWorldEntity *)m_pOwner)->m_vTranslation + vDirection, TNULL, 0.01f, TNULL);
    }
    case 0x1B: {
        if (m_pBehaviour->GetSelectedEnemy() == TNULL)
            break;
        TFLOAT fRadius;
        if (GetEnemy()->m_iWeapon == -1)
            fRadius = 1.4f;
        else
            fRadius = -1.0f;
        TVector4 vPoint;
        if (!GetEnemyBehaviour()->FindPointAroundTarget(&vPoint, fRadius, -1, TNULL, TTRUE, TTRUE, TTRUE))
            break;
        m_fAttackTimeLeft = GetRepathTime();
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iUnk);
    }
    case 0x1D: {
        ANTWorldEntity *pTarget = (ANTWorldEntity *)m_pBehaviour->GetSelectedEnemy();
        if (pTarget == TNULL)
            break;
        TFLOAT fRadius = ((ANTWorldEntity *)m_pOwner)->m_fEntityRadius + pTarget->m_fEntityRadius;
        TVector4 vPoint;
        if (!GetEnemyBehaviour()->FindPointAroundTarget(&vPoint, fRadius, -1, TNULL, TTRUE, TTRUE, TTRUE))
            break;
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x1D);
    }
    case 0x2A:
        if (!GetEnemyBehaviour()->FindRetreatPoint(TNULL, TNULL, 3.5f))
            break;
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x2A);
    case 0x24: {
        TVector4 vPoint;
        if (!GetEnemy()->GetLurePosition(&vPoint))
            break;
        return !m_pNavigator->BuildPath(vPoint, TNULL, 0.01f, TNULL);
    }
    case 0x25:
        GetEnemy()->ClearLure();
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x25);
    case 0x20:
        m_fTaskTime = ARandom::GetSingleton()->m_oRandom.GetFloat();
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iUnk);
    case 0x1F:
        m_pNavigator->Stop(1);
        m_fTaskTime = GetAttackWaitTime();
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x1F);
    case 0x1C:
    case 0x21:
        if (!GetEnemyBehaviour()->FaceTarget((ANTWorldEntity *)m_pBehaviour->GetSelectedEnemy(), 0))
            break;
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iUnk);
    case 0x29:
        GetEnemy()->EndStun();
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0x29);
    case 0:
    case 0x18: {
        AAINavigator *pNavigator = m_pNavigator;
        return !pNavigator->BuildPath(m_pBehaviour->GetWanderPosition(2.0f), TNULL, 0.01f, TNULL);
    }
    case 1: {
        if (((TObject *)((TUINT8 *)m_pOwner + 0x18))->IsA(&AEnemy::ms_oClass)) {
            const TVector4 &rTarget = m_pBehaviour->GetPathNodePosition();
            if (rTarget.IsEqual(TVector4::VEC_ZERO) != TTRUE) {
                if (m_pNavigator->BuildPath(rTarget, TNULL, 0.01f, TNULL)) {
                    if (m_pNavigator->IsNearEndGoal(0.2f))
                        m_pBehaviour->AdvancePathNode();
                    break;
                }
                if (m_pNavigator->IsNearEndGoal(0.2f))
                    m_pBehaviour->AdvancePathNode();
                return TTRUE;
            }
        }
        AAINavigator *pNavigator = m_pNavigator;
        return !pNavigator->BuildPath(m_pBehaviour->GetWanderPosition(3.0f), TNULL, 0.01f, TNULL);
    }
    default:
        return AAISchedule::StartTask(a_iUnk);
    }
    return TFALSE;
}

void AEnemySchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0x18:
    case 0x19:
    case 0x1B:
    case 0x1C:
    case 0x21:
    case 0x24:
        OnTaskFinished(a_iUnk, 0);
        return;
    case 0x1E:
    case 0x25:
        if (!IsTaskTimeUp())
            return;
        OnTaskFinished(a_iUnk, 0);
        return;
    case 0x10:
        if (!IsTaskTimeUp() && (static_cast<ANTWorldEntity *>(m_pOwner)->m_ucEntityBits & 0x10))
            return;
        OnTaskFinished(0x10, 0);
        return;
    case 0x27:
        if (!IsKnockbackDone(a_fDeltaTime))
            return;
        m_iKnockbackTask = 0;
        OnTaskFinished(0x27, 0);
        return;
    case 0x28:
        if (m_pManager->GetTaskTime() < GetTask28Time())
            return;
        OnTaskFinished(a_iUnk, 0);
        return;
    case 0x29:
        if (m_pManager->GetTaskTime() < GetTask29Time())
            return;
        OnTaskFinished(0x29, 0);
        return;
    case 0x1F:
    case 0x20:
        if (m_pManager->GetTaskTime() > m_fTaskTime) {
            OnTaskFinished(a_iUnk, 0);
            return;
        }
        GetEnemyBehaviour()->FaceSelectedEnemy(0);
        return;
    case 0x1A:
        if (!IsTaskTimeUp()) {
            m_fAttackTimeLeft -= a_fDeltaTime;
            if (m_fAttackTimeLeft > 0.0f) {
                UpdateMoveTask(a_fDeltaTime);
                return;
            }
            m_fAttackTimeLeft = GetRepathTime();
            TVector4 oPoint;
            if (GetEnemyBehaviour()->FindPointAroundTarget(&oPoint, -1.0f, -1, TNULL, TTRUE, TTRUE, TTRUE)) {
                m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iUnk);
                return;
            }
        }
        OnTaskFailed(a_iUnk);
        return;
    case 0x2A: {
        TFLOAT fDistance = GetEnemyBehaviour()->GetBestEnemyDistanceSq();
        if (fDistance >= GetBackOffDistance() * GetBackOffDistance() || IsTaskTimeUp()) {
            OnTaskFinished(0x2A, 0);
            return;
        }
        UpdateMoveTask(a_fDeltaTime);
        return;
    }
    case 0x1D:
        if (m_pManager->GetTaskTime() <= GetAttackMoveTime()) {
            if (GetEnemyBehaviour()->GetSelectedEnemyDistanceSq() > GetEnemyBehaviour()->GetWantedDistanceSq()) {
                UpdateMoveTask(a_fDeltaTime);
                return;
            }
            OnTaskFinished(a_iUnk, 0);
            return;
        }
        StartTask(a_iUnk);
        UpdateMoveTask(a_fDeltaTime);
        return;
    case 0x22:
        if (m_pManager->GetTaskTimeLimit() <= 0.0f)
            return;
        if (!(static_cast<ANTWorldEntity *>(m_pOwner)->m_ucEntityBits & 0x10) ||
            m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit()) {
            OnTaskFinished(a_iUnk, 0);
            return;
        }
        GetEnemy()->UpdateDeathFade(m_pManager->GetTaskTime(), m_pManager->GetTaskTimeLimit());
        return;
    case 0x23:
        if (!GetEnemy()->m_oEnemyFlags2.IsSet(3)) {
            OnTaskFinished(0x23, 0);
            return;
        }
        GetEnemy()->m_pAnimatable->KillAllAnimations();
        return;
    case 0x26:
        if ((GetEnemy()->m_fStunTimeLeft > 0.0f || GetEnemy()->IsHitAnimationDone()) && !GetEnemy()->IsDead())
            return;
        OnTaskFinished(a_iUnk, 0);
        return;
    case 9:
        if (!IsTaskTimeUp() && static_cast<ANTWorldEntity *>(m_pOwner)->GetState() == 3)
            return;
        OnTaskFinished(m_pManager->GetCurrentTask(), 0);
        return;
    case 0xA:
        if (!IsTaskTimeUp() && static_cast<ANTWorldEntity *>(m_pOwner)->GetState() == 0x81)
            return;
        OnTaskFinished(m_pManager->GetCurrentTask(), 0);
        return;
    case 0xB:
        if (!IsTaskTimeUp() && static_cast<ANTWorldEntity *>(m_pOwner)->GetState() == 0xB)
            return;
        OnTaskFinished(m_pManager->GetCurrentTask(), 0);
        return;
    case 0xF: {
        if (IsTaskTimeUp())
            OnTaskFinished(m_pManager->GetCurrentTask(), 0);
        if (!m_pBehaviour->GetSelectedEnemy())
            return;
        m_fRepathTime -= a_fDeltaTime;
        if (m_fRepathTime > 0.0f)
            return;
        TVector4 oTarget;
        static_cast<ANTWorldEntity *>(m_pBehaviour->GetSelectedEnemy())->GetPosition(oTarget);
        if (TVector4::DistanceSq(oTarget, static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation) >
            GetBackOffDistance() * GetBackOffDistance())
            return;
        OnTaskFinished(m_pManager->GetCurrentTask(), 0);
        return;
    }
    default:
        AAISchedule::UpdateTask(a_iUnk, a_fDeltaTime);
        return;
    }
}

void AEnemySchedule::OnTaskFailed(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1D:
        m_pNavigator->Stop(1);
        static_cast<ANTWorldEntity *>(m_pOwner)->SetState(2, -1.0f);
        break;
    case 0x1B:
    case 0x1C:
    case 0x20:
    case 0x21:
        static_cast<ANTWorldEntity *>(m_pOwner)->SetState(2, -1.0f);
        break;
    case 0x19:
        OnTaskFinished(0x19, 0);
        break;
    }
    ANTCharEntity &rOwner = *static_cast<ANTCharEntity *>(m_pOwner);
    static_cast<AEnemy &>(rOwner).StopHitAnimation();
    if (GetEnemy()->m_oEnemyFlags2.IsSet(3)) {
        m_iRunning = 0;
        m_pBehaviour->OnScheduleFinished(m_pManager->GetSchedule(), (void *)TTRUE);
    } else {
        AAISchedule::OnTaskFailed(a_iUnk);
    }
}

// Forgets the enemy's last attack.
// Stand-in for a stripped function's -1.0f, which follows slot 14's
// constant in the original's .rodata.
static TSTRIPPED TFLOAT StrippedNegOne() { return -1.0f; }

static inline void ClearAttack(AEnemy *a_pEnemy)
{
    a_pEnemy->m_iLastAttack = -1;
    a_pEnemy->m_iKnockbackKind = 0;
}

void AEnemySchedule::OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk)
{
    // Four case groups with the same code (the original's switch tree keeps
    // them apart; the compiler merges the copies).
    switch (a_iUnk) {
    case 9:
    case 0xA:
    case 0xB:
        ClearAttack(GetEnemy());
        break;
    case 0xC:
    case 0xD:
    case 0xE:
        ClearAttack(GetEnemy());
        break;
    case 0x27:
        ClearAttack(GetEnemy());
        break;
    case 0x28:
    case 0x29:
        ClearAttack(GetEnemy());
        break;
    case 0x1A:
        m_pNavigator->Stop(1);
        break;
    case 0x22:
        GetEnemy()->NotifyRemoved();
        break;
    case 0x1D:
        m_pNavigator->Stop(1);
        break;
    }
    AAISchedule::OnTaskFinished(a_iUnk, a_bUnk);
}

TBOOL AEnemySchedule::StartKnockbackTask()
{
    TINT iUnk = GetEnemy()->m_iKnockbackKind;
    GetEnemy()->LaunchKnockback(iUnk);
    switch (iUnk) {
    case 0:
        m_iKnockbackTask = 0xF;
        break;
    case 1:
        m_iKnockbackTask = 9;
        break;
    case 2:
        m_iKnockbackTask = 0xA;
        break;
    case 3:
        m_iKnockbackTask = 0xB;
        break;
    case 4:
    case 7:
        m_iKnockbackTask = 0xC;
        break;
    case 5:
    case 8:
        m_iKnockbackTask = 0xD;
        break;
    case 6:
    case 9:
        m_iKnockbackTask = 0xE;
        break;
    default:
        return 0;
    }
    return 1;
}

// The owner's motor component.
static inline AMotorComponentView *OwnerMotor(const AEnemySchedule *a_pSchedule)
{
    return static_cast<ANTWorldEntity *>(a_pSchedule->m_pOwner)->m_oComponents.GetMotor();
}

TBOOL AEnemySchedule::IsKnockbackDone(TFLOAT a_fDeltaTime)
{
    TBOOL bDone;
    switch (m_iKnockbackTask) {
    case 9: {
        bDone = TFALSE;
        TFLOAT fTime = m_pManager->m_fTaskTime;
        if (fTime >= GetMinJumpTime())
            bDone = OwnerMotor(this)->IsOnGround() == TTRUE;
        return bDone;
    }
    case 0xA:
    case 0xB:
        bDone = TFALSE;
        if (GetEnemy()->IsHitAnimationDone() == 0)
            bDone = OwnerMotor(this)->IsOnGround() == TTRUE;
        return bDone;
    case 0xC:
    case 0xD:
    case 0xE:
        if (GetEnemy()->IsHitAnimationDone() == 0 && OwnerMotor(this)->IsOnGround() == TTRUE) {
            OwnerMotor(this)->SetGravityDisabled(TTRUE);
            OwnerMotor(this)->SetSteeringEnabled(1);
            return TTRUE;
        }
        return TFALSE;
    }
    return TTRUE;
}

TBOOL AEnemySchedule::StartSchedule(TINT a_iUnk)
{
    if (m_iRunning != 0 && CanScheduleInterrupt(a_iUnk))
        OnTaskFailed(m_pManager->GetCurrentTask());
    return AAISchedule::StartSchedule(a_iUnk);
}

void *AEnemySchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oAEnemyScheduleSchedules.m_iFirstId)
        bInRange = a_iUnk < g_oAEnemyScheduleSchedules.m_iFirstId + 0xB;
    if (bInRange)
        return g_oAEnemyScheduleSchedules.Get(a_iUnk);
    return AAISchedule::GetScheduleData(a_iUnk);
}

TClass AEnemySchedule::ms_oClass("AEnemySchedule", &AAISchedule::ms_oClass,
                                 AEnemySchedule::CreateTObject,
                                 AEnemySchedule::CreateTObjectInPlace,
                                 AEnemySchedule::InitialiseClass,
                                 AEnemySchedule::DeinitialiseClass,
                                 0x10000, sizeof(AEnemySchedule), 4);

// The schedule definitions built by InitialiseClass (its constructor sets
// the first id to -1, after the TClass in the static initialiser).
AAIScheduleTable<11> g_oAEnemyScheduleSchedules;
