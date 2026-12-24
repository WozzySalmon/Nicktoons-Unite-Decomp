// Unit 0x7F0DADD4-0x7F0DC3B4 (was game/Unk7F0DADD4.cpp):
// AGhostSchedule (include/game/AGhostSchedule.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TVector4.h"
#include "game/TUnk80195B28.h"
#include "game/AGhostSchedule.h"
#include "game/AGhost.h"
#include "game/AAINavigator.h"
#include "game/AAIBehaviour.h"
#include "game/ANTCharEntity.h"
#include "game/AEnemy.h"
#include "game/AGhostBehaviour.h"
#include "game/AGhostGuard.h"
#include "game/AGhostPirateSchedule.h"
#include "game/TUnk7F0DB188Target.h"
#include "game/TUnk7F0EDF34.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"

extern const TPString8 lbl_80197044 __asm__("lbl_80197044");

// The schedules' task tables have external linkage and are first declared
// without a size: InitialiseClass reaches the 8-byte one (in .sdata2) with
// lis/addi, and they are written to .rodata before the code's data.
extern const TUnk7F1C2378Pair s_aAGhostScheduleSwingAttackTasks[];
extern const TUnk7F1C2378Pair s_aAGhostScheduleChargeAttackTasks[];
extern const TUnk7F1C2378Pair s_aAGhostScheduleSideStepTasks[];
extern const TUnk7F1C2378Pair s_aAGhostSchedulePossessEntityTasks[];
extern const TUnk7F1C2378Pair s_aAGhostScheduleHideInPropTasks[];
extern const TUnk7F1C2378Pair s_aAGhostScheduleInitExorcisedTasks[];
extern const TUnk7F1C2378Pair s_aAGhostScheduleHitShieldTasks[];
extern const TUnk7F1C2378Pair s_aAGhostScheduleRetreatTasks[];
extern const TUnk7F1C2378Pair s_aAGhostScheduleDeathTasks[];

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

const TUnk7F1C2378Pair s_aAGhostScheduleSwingAttackTasks[5] = {
    {26, 3.0f}, {32, 0.0f}, {73, 0.0f}, {76, 1.1f}, {31, 0.0f},
};
const TUnk7F1C2378Pair s_aAGhostScheduleChargeAttackTasks[3] = {
    {26, 3.0f}, {79, 3.33f}, {31, 0.0f},
};
const TUnk7F1C2378Pair s_aAGhostScheduleSideStepTasks[2] = {
    {75, 0.0f}, {84, 0.0f},
};
const TUnk7F1C2378Pair s_aAGhostSchedulePossessEntityTasks[4] = {
    {70, 0.0f}, {72, 1.2f}, {81, 0.0f}, {83, 1.17f},
};
const TUnk7F1C2378Pair s_aAGhostScheduleHideInPropTasks[4] = {
    {70, 2.5f}, {72, 1.2f}, {82, 0.0f}, {83, 1.17f},
};
const TUnk7F1C2378Pair s_aAGhostScheduleInitExorcisedTasks[1] = {
    {83, 1.17f},
};
const TUnk7F1C2378Pair s_aAGhostScheduleHitShieldTasks[2] = {
    {7, 0.0f}, {85, 0.7f},
};
const TUnk7F1C2378Pair s_aAGhostScheduleRetreatTasks[3] = {
    {7, 0.0f}, {15, 4.0f}, {34, 1.3f},
};
const TUnk7F1C2378Pair s_aAGhostScheduleDeathTasks[3] = {
    {7, 0.0f}, {16, 1.21f}, {34, 1.02f},
};

TClass *AGhostSchedule::GetClass() const { return &ms_oClass; }
TObject *AGhostSchedule::CreateTObject() { return new AGhostSchedule(); }
TObject *AGhostSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostSchedule(); }

AGhostSchedule::AGhostSchedule()
{
    m_fUnk5C = 0.0f;
    m_fUnk60 = 0.0f;
    m_fUnk64 = 0.0f;
    m_iUnk58 = 0;
    m_vUnk70 = TVector4::VEC_ZERO;
    AppendCustomInterruptToSchedule(0, s_aiUnkTasksGhost, 0xB);
    AppendCustomInterruptToSchedule(1, s_aiUnkTasksGhost, 0xB);
    AppendCustomInterruptToSchedule(4, s_aiHitShieldTasks, 0xA);
    AppendCustomInterruptToSchedule(0xF, s_aiUnkTasksGhost, 0xB);
    AppendCustomInterruptToSchedule(0xD, s_aiUnkTasksGhost, 0xB);
    AppendCustomInterruptToSchedule(0x11, s_aiUnkTasksGhost, 0xB);
    AppendCustomInterruptToSchedule(0x13, &s_iInitExorcisedTask, 1);
    SetKnockbackInterrupts(&s_iGhostTask);
}

AGhost *AGhostSchedule::Unk7F0DAF60()
{
    // The enemy is 0x10 before its ANTCharEntity part (AEnemy's list-node base).
    return (AGhost *)((TUINT8 *)m_pUnk0C - 0x10);
}

AAIBehaviour *AGhostSchedule::Unk7F0DAF6C()
{
    return m_pUnk20;
}

void AGhostSchedule::InitialiseClass()
{
    const void *pList = s_aiUnkTasksGhost;
    g_oUnk801288B0.m_iUnk0 = 0x30;
    g_oUnk801288B0.Get(0x30)->Unk7F1C27E4(0x30, s_aAGhostScheduleSwingAttackTasks, 5, pList, 0xB, "GHOSTSCHEDULE_SwingAttack");
    g_oUnk801288B0.Get(0x31)->Unk7F1C27E4(0x31, s_aAGhostScheduleChargeAttackTasks, 3, pList, 0xB, "GHOSTSCHEDULE_ChargeAttack");
    g_oUnk801288B0.Get(0x32)->Unk7F1C27E4(0x32, s_aAGhostScheduleSideStepTasks, 2, s_aiSideStepTasks, 9, "GHOSTSCHEDULE_SideStep");
    g_oUnk801288B0.Get(0x33)->Unk7F1C27E4(0x33, s_aAGhostSchedulePossessEntityTasks, 4, pList, 0xB, "GHOSTSCHEDULE_PossessEntity");
    g_oUnk801288B0.Get(0x34)->Unk7F1C27E4(0x34, s_aAGhostScheduleHideInPropTasks, 4, pList, 0xB, "GHOSTSCHEDULE_HideInProp");
    g_oUnk801288B0.Get(0x35)->Unk7F1C27E4(0x35, s_aAGhostScheduleInitExorcisedTasks, 1, pList, 0xB, "GHOSTSCHEDULE_InitExorcised");
    g_oUnk801288B0.Get(0x36)->Unk7F1C27E4(0x36, s_aAGhostScheduleHitShieldTasks, 2, s_aiHitShieldTasks, 0xA, "GHOSTSCHEDULE_HitShield");
    g_oUnk801288B0.Get(0x37)->Unk7F1C27E4(0x37, s_aAGhostScheduleRetreatTasks, 3, TNULL, 0, "GHOSTSCHEDULE_Retreat");
    g_oUnk801288B0.Get(0x38)->Unk7F1C27E4(0x38, s_aAGhostScheduleDeathTasks, 3, TNULL, 0, "GHOSTSCHEDULE_Death");
}

void AGhostSchedule::DeinitialiseClass() {}

TBOOL AGhostSchedule::StartTask(TINT a_iUnk)
{
    m_pUnk18->m_fUnkC = 0.0f;
    switch (a_iUnk) {
    case 0x4C:
        if (static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->IsWithinAttackRange(1.0f, TNULL)) {
            static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMotor->Unk26();
            return m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), a_iUnk);
        }
        return TFALSE;
    case 0x4D: {
        m_vUnk70 = TVector4::VEC_ZERO;
        m_pUnk20->GetEnemyPosition(&m_vUnk70);
        TVector4 vDirection = m_vUnk70 - static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation;
        vDirection.NormaliseXZ();
        return !m_pUnk24->FaceDirection(vDirection);
    }
    case 0x4F:
        Unk7F0DAF60()->SetFloating(1);
        return m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), 0x4F);
    case 0x46: {
        if (static_cast<AGhostBehaviour *>(Unk7F0DAF6C())
                ->IsWithinAttackRange(1.0f, (ANTWorldEntity *)static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_pUnk124)) {
            OnTaskFinished(0x46, TFALSE);
            return TTRUE;
        }
        TVector4 vPoint;
        if (static_cast<AGhostBehaviour *>(Unk7F0DAF6C())
                ->FindPointAroundTarget(&vPoint, -1.0f, -1,
                              (ANTWorldEntity *)static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_pUnk124, TTRUE, TTRUE,
                              TTRUE))
            return m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), 0x46);
        return TFALSE;
    }
    case 0x47:
        return AEnemySchedule::StartTask(4);
    case 0x48: {
        TUnk7F0DB188Target *pTarget = (TUnk7F0DB188Target *)static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_pUnk124;
        if (static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->IsWithinAttackRange(1.0f, pTarget)) {
            if (static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_iUnk120 == 0) {
                if (pTarget->HasUnk2F0())
                    return TFALSE;
                static_cast<AMotorComponent *>(pTarget->m_oComponents.m_pMotor)->Unk37(1);
            }
            TFLOAT fDistance =
                TVector4::Distance(pTarget->m_vTranslation, static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation);
            static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMotor->Unk13(fDistance / 1.2f);
            Unk7F0DAF60()->SetGhostState(2);
            if (!m_pUnk24->BuildPath(pTarget->m_vTranslation, TNULL, 0.01f, TNULL)) {
                Unk7F0DAF6C()->HandleTaskStart(m_pUnk18->GetSchedule(), a_iUnk);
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
        Unk7F0DAF60()->SetGhostState(5);
        return TTRUE;
    case 0x52:
        Unk7F0DAF60()->SetGhostState(6);
        if (static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_iUnk120 == 1)
            ((TUnk7F0DB188Target *)static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_pUnk124)->Unk94(Unk7F0DAF60());
        return TTRUE;
    case 0x53:
        static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMotor->Unk7F0BB154(Unk7F0DAF60()->m_vUnk450, 0.5f, -15.0f);
        Unk7F0DAF60()->Unk7F0D9464(0);
        Unk7F0DAF60()->SetGhostState(0);
        return m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), a_iUnk);
    case 0x54: {
        TVector4 vGoal = static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->FindDashPosition();
        TVector4 vFacing = Unk7F0DAF60()->GetFacing();
        return !m_pUnk24->BuildPath(vGoal, TNULL, 0.01f, &vFacing);
    }
    case 0x55:
        return m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), 0x55);
    }
    return AEnemySchedule::StartTask(a_iUnk);
}

void AGhostSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0x0F:
        if (m_pUnk20->m_oFlags1C.IsSet(4)) {
            if (m_pUnk20->GetSelectedEnemy() == TNULL || m_pUnk20->GetPathNode() != TNULL)
                OnTaskFinished(m_pUnk18->GetCurrentTask(), TFALSE);
        }
    case 9:
    case 0x4C:
    case 0x53:
    case 0x55:
        if (Unk7F0C7660())
            OnTaskFinished(a_iUnk, TFALSE);
        return;
    case 0x4F:
        switch (Unk7F0DAF60()->m_iUnk428) {
        case -1:
            OnTaskFailed(0x4F);
            return;
        case 0:
            static_cast<AGhostBehaviour *>(m_pUnk20)->FaceSelectedEnemy(0);
            return;
        case 1:
        case 2:
            if (Unk7F0C7660())
                OnTaskFinished(a_iUnk, TFALSE);
            return;
        }
        return;
    case 0x54:
        static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->FaceSelectedEnemy(0);
        UpdateMoveTask(a_fDeltaTime);
        return;
    case 0x46: {
        ANTWorldEntity *pTarget = (ANTWorldEntity *)static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_pUnk124;
        if (pTarget == TNULL)
            OnTaskFailed(0x46);
        if ((Unk7F0C7660() && static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->IsWithinAttackRange(1.0f, pTarget)) ||
            static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->IsWithinAttackRange(0.55f, pTarget))
            OnTaskFinished(a_iUnk, TFALSE);
        else
            UpdateMoveTask(a_fDeltaTime);
        return;
    }
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4D:
        OnTaskFinished(a_iUnk, TFALSE);
        return;
    case 0x51:
    case 0x52:
        if (static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_pUnk124 == TNULL)
            OnTaskFinished(a_iUnk, TFALSE);
        return;
    case 0x48:
        if (static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_pUnk124 == TNULL ||
            ((ANTWorldEntity *)static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_pUnk124)->IsVisible() == 0) {
            OnTaskFailed(0x48);
            return;
        }
        if (static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_iUnk120 == 0 &&
            ((TUnk7F0DB188Target *)static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_pUnk124)->HasUnk2F0()) {
            OnTaskFailed(a_iUnk);
            return;
        }
        if (Unk7F0C7660()) {
            OnTaskFinished(a_iUnk, TFALSE);
            return;
        }
        if (m_pUnk18->m_fUnkC > 0.5f)
            Unk7F0DAF60()->UpdateDeathFade(m_pUnk18->m_fUnkC - 0.5f, m_pUnk18->Unk7F0E8424() - 0.4f);
        UpdateMoveTask(a_fDeltaTime);
        return;
    case 0x47: {
        TVector4 vTarget = ((ANTWorldEntity *)static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->m_pUnk124)->m_vTranslation;
        if (TVector4::DistanceSqXZ(vTarget, static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation) <= m_fUnk60)
            OnTaskFinished(0x47, TFALSE);
        else
            AEnemySchedule::UpdateTask(4, a_fDeltaTime);
        return;
    }
    }
    AEnemySchedule::UpdateTask(a_iUnk, a_fDeltaTime);
}

void AGhostSchedule::OnTaskFailed(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x4F:
        static_cast<AGhost *>(Unk7F0DAF60())->SetFloating(0);
        static_cast<AGhost *>(Unk7F0DAF60())->SetGhostState(3);
        m_vUnk70 = TVector4::VEC_ZERO;
        m_iUnk58 = 0;
        ((AAINavigator *)m_pUnk24)->Stop(1);
        AEnemySchedule::OnTaskFailed(0x4F);
        break;
    case 0x48:
        ((AAINavigator *)m_pUnk24)->Stop(1);
        static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->Unk7F0DAAB0();
        AEnemySchedule::OnTaskFailed(0x48);
        break;
    default:
        AEnemySchedule::OnTaskFailed(a_iUnk);
        break;
    }
}

void AGhostSchedule::OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk)
{
    switch (a_iUnk) {
    case 0x49:
        if (!Unk7F0DAF60()->MatchTargetPhase())
            OnTaskFailed(0x49);
        break;
    case 0x4A:
        if (Unk7F0DAF60()->m_iUnk430 != 3)
            Unk7F0DAF60()->SetGhostState(3);
        break;
    case 0x4B:
        if (Unk7F0DAF60()->m_iUnk430 != 0)
            Unk7F0DAF60()->SetGhostState(0);
        break;
    case 0x4F:
        Unk7F0DAF60()->SetFloating(0);
        Unk7F0DAF60()->SetGhostState(3);
        m_vUnk70 = TVector4::VEC_ZERO;
        m_iUnk58 = 0;
        break;
    case 0x46: {
        TVector4 vPosition = Unk7F0DAF60()->m_vTranslation;
        Unk7F0DAF60()->Unk7F0D9464(1);
        break;
    }
    case 0x51:
        Unk7F0DAF60()->Unk7F0D9464(0);
        break;
    case 0x52:
        Unk7F0DAF60()->Unk7F0D9464(0);
        break;
    case 0x10:
        if (Unk7F0DAF60()->IsA(&AGhostGuard::ms_oClass)) {
            TRef<AModelInstance> refModel = Unk7F0DAF60()->m_pAnimD0->GetModelRef();
            TINT iBone = refModel->Unk7F05C1C0(TString8("c_tail6"));
            TMatrix44 mBone;
            refModel->Unk7F05C25C(iBone, mBone);
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197044, mBone.GetTranslation(), TVector4::VEC_NEGY, TTRUE);
        }
        break;
    }
    AEnemySchedule::OnTaskFinished(a_iUnk, a_bUnk);
}

TINT AGhostSchedule::Unk7F0DC1C0()
{
    return 1;
}

TFLOAT AGhostSchedule::Unk7F0C7600()
{
    TINT iState = Unk7F0DAF60()->m_iUnk174;
    switch (iState) {
    case 13:
        return TUnk80195B28::ms_pSingleton->m_pUnk4->m_fUnk2C;
    case 12:
        return TUnk80195B28::ms_pSingleton->m_pUnk4->m_fUnk30;
    default:
        return 0.5f;
    }
}

void *AGhostSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk801288B0.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk801288B0.m_iUnk0 + 9);
    if (bInRange)
        return g_oUnk801288B0.Get(a_iUnk);
    return AEnemySchedule::GetScheduleData(a_iUnk);
}

TFLOAT AGhostSchedule::StrippedNegOne() { return -1.0f; }


TClass AGhostSchedule::ms_oClass("AGhostSchedule", &AEnemySchedule::ms_oClass,
                                  AGhostSchedule::CreateTObject,
                                  AGhostSchedule::CreateTObjectInPlace,
                                  AGhostSchedule::InitialiseClass,
                                  AGhostSchedule::DeinitialiseClass,
                                  0x10000, sizeof(AGhostSchedule), 16);

TUnk7F1C27E4Table<10> g_oUnk801288B0;
