// Unit 0x7F0F69C8-0x7F0F73B0 (was game/AWalkerSchedule.cpp):
// AWalkerSchedule (include/game/AWalkerSchedule.h).

#include <new>
// AWalkerSchedule.h's inline UnkStripped supplies the four zero bytes right
// after "bad_alloc"; TRenderName.h supplies the "[ERROR]" string that
// follows them, with no code in this unit using it.
#include "game/AWalkerSchedule.h"
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "game/AApplication.h"
#include "game/ASSeqState.h"
#include "game/AAIBehaviour.h"
#include "game/AEnemy.h"
#include "game/AWalkerBehaviour.h"
#include "game/AAINavigator.h"
#include "game/ABossData.h"
#include "game/AGameStateController.h"

extern TPString8Static s_strAWalkerScheduleL1CS2;

// The task lists, in the order they appear in the original's .rodata.
extern const AAITask s_aAWalkerScheduleUnk524[3] = {
    {7, 0.0f}, {0x21, 0.0f}, {0x7D, 2.0f},
};
extern const AAITask s_aAWalkerScheduleUnk53C[4] = {
    {0x1B, 0.0f}, {4, 0.0f}, {0x7E, 1.5f}, {0x0F, 0.0f},
};
extern const AAITask s_aAWalkerScheduleUnk55C[4] = {
    {0x21, 0.0f}, {0x80, 0.45f}, {0x81, 0.75f}, {0x7F, 1.5f},
};
extern const AAITask s_aAWalkerScheduleUnk57C[3] = {
    {0x21, 0.0f}, {0x82, 2.48f}, {0x0F, 0.0f},
};
extern const AAITask s_aAWalkerScheduleUnk594[3] = {
    {0x84, 0.64f}, {0x0F, 2.0f}, {0x83, 1.3f},
};

// The two int lists after the vtable and the class name.
static const TINT s_aiAWalkerScheduleUnk730[10] = {
    0x56, 4, 0x16, 0x17, 0x10, 9, 10, 11, 0x13, 0x14,
};
static const TINT s_aiAWalkerScheduleUnk758[14] = {
    0x55, 0x56, 0x57, 0x58, 0x59, 4, 0x16, 0x17, 0x10, 9, 10, 11, 0x13, 0x14,
};

TClass *AWalkerSchedule::GetClass() const { return &ms_oClass; }
TObject *AWalkerSchedule::CreateTObject() { return new AWalkerSchedule(); }
TObject *AWalkerSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWalkerSchedule(); }

AWalkerSchedule::AWalkerSchedule()
{
    AppendCustomInterruptToSchedule(0, s_aiAWalkerScheduleUnk758, 14);
    AppendCustomInterruptToSchedule(1, s_aiAWalkerScheduleUnk758, 14);
}

void AWalkerSchedule::InitialiseClass()
{
    g_oWalkerSchedules.m_iFirstId = 0x55;
    g_oWalkerSchedules.Get(0x55)->SetSchedule(0x55, s_aAWalkerScheduleUnk524, 3, TNULL, 0, "Walker_Summon");
    const void *pList = s_aiAWalkerScheduleUnk730;
    g_oWalkerSchedules.Get(0x56)->SetSchedule(0x56, s_aAWalkerScheduleUnk53C, 4, pList, 10, "Walker_JumpSlam");
    g_oWalkerSchedules.Get(0x59)->SetSchedule(0x59, s_aAWalkerScheduleUnk594, 3, TNULL, 0, "Walker_Teleport");
    g_oWalkerSchedules.Get(0x57)->SetSchedule(0x57, s_aAWalkerScheduleUnk55C, 4, pList, 10, "Walker_Charge");
    g_oWalkerSchedules.Get(0x58)->SetSchedule(0x58, s_aAWalkerScheduleUnk57C, 3, pList, 10, "Walker_GhostBlast");
}

void AWalkerSchedule::DeinitialiseClass() {}

void AWalkerSchedule::OnTaskFailed(TINT a_iTask)
{
    AWalkerSchedule *pThis = this;
    TINT iUnk = a_iTask;
    switch (iUnk) {
    case 0x7D:
    case 0x7E:
    case 0x7F:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
        pThis->OnTaskFinished(iUnk, 0);
        break;
    }
    AEnemySchedule::OnTaskFailed(iUnk);
}

void AWalkerSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    AWalkerSchedule *pThis = this;
    pThis->m_fWalkerTaskTime = -1.0f;
    switch (a_iTask) {
    case 0x10: {
        // The owner is the enemy's entity part, 0x10 into AEnemy. The
        // pointer step is written out to avoid a compiler null check.
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
        pEnemy->NotifyRemoved();
        AGameStateController *pSingleton = AGameStateController::ms_pSingleton;
        ASSeqState *pState = new ASSeqState(*static_cast<const TString8 *>(s_strAWalkerScheduleL1CS2.m_oString), 1);
        pSingleton->PushState(pState);
        return;
    }
    case 0x7E:
        pThis->m_fWalkerTaskTime = ABossData::ms_pSingleton->m_pTuning->m_fWalkerTaskTime1;
        AEnemySchedule::OnTaskFinished(a_iTask, a_bStartNext);
        return;
    case 0x82:
        pThis->m_fWalkerTaskTime = ABossData::ms_pSingleton->m_pTuning->m_fWalkerTaskTime2;
        AEnemySchedule::OnTaskFinished(a_iTask, a_bStartNext);
        return;
    }
    AEnemySchedule::OnTaskFinished(a_iTask, a_bStartNext);
}

TBOOL AWalkerSchedule::StartTask(TINT a_iTask)
{
    switch (a_iTask) {
    case 0x7D:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x4E, -1.0f);
        return TTRUE;
    case 0x7E:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x55, -1.0f);
        return TTRUE;
    case 0x7F:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x54, -1.0f);
        return TTRUE;
    case 0x81:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x56, -1.0f);
        return TTRUE;
    case 0x80:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x57, -1.0f);
        return TTRUE;
    case 0x82: {
        ((ANTWorldEntity *)m_pOwner)->SetState(0x58, -1.0f);
        ((AWalkerBehaviour *)m_pBehaviour)->m_fCountdown = 4.0f;
        return TTRUE;
    }
    case 0x83:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x59, -1.0f);
        return TTRUE;
    case 0x84:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x5A, -1.0f);
        return TTRUE;
    case 0x1B: {
        if (m_pBehaviour->GetSelectedEnemy()) {
            TVector4 oTarget;
            TVector4 oPos;
            ((AAIBehaviour *)GetEnemyBehaviour())->GetEnemyPosition(&oTarget);
            ((ANTWorldEntity *)m_pOwner)->GetPosition(oPos);
            oTarget -= oPos;
            // The distance becomes the step length: 3 beyond 4.5, 2 beyond
            // 3.5, 1 beyond 2.5, else no step.
            TFLOAT fForce = oTarget.MagnitudeXZ();
            oTarget.NormaliseXZ();
            if (fForce > 4.5f)
                fForce = 3.0f;
            else if (fForce > 3.5f)
                fForce = 2.0f;
            else if (fForce > 2.5f)
                fForce = 1.0f;
            else
                fForce = 0.0f;
            if (fForce > 0.0f) {
                AAINavigator *pNavigator = (AAINavigator *)((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pNavigator;
                return !pNavigator->BuildPath(oPos + oTarget * fForce, 0, 0.5f, 0);
            }
        }
        return TTRUE;
    }
    case 0x10:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x83, -1.0f);
        return TTRUE;
    }
    return AEnemySchedule::StartTask(a_iTask);
}

// The original has one call each of IsTaskTimeUp and OnTaskFinished(a_iUnk, 0),
// shared by the cases in this block order: the labels reproduce it.
void AWalkerSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 9:
        if (((ANTWorldEntity *)m_pOwner)->m_ucEntityBits & 1)
            OnTaskFinished(9, 0);
        goto check;
    case 0xF: {
        TFLOAT fTime = m_fWalkerTaskTime;
        if (fTime > 0.0f && m_pManager->m_fTaskTime > fTime)
            goto change;
        if (fTime >= 0.0f)
            return;
    }
    case 0x10:
    case 0x7D:
    case 0x7E:
    case 0x7F:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    check:
        if (!IsTaskTimeUp())
            return;
    change:
        OnTaskFinished(a_iTask, 0);
        break;
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
        break;
    }
}

void AWalkerSchedule::OnCatchMissed()
{
    this->StartSchedule(0x56);
}

void *AWalkerSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oWalkerSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oWalkerSchedules.m_iFirstId + 5);
    if (bInRange)
        return g_oWalkerSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT AWalkerSchedule::StrippedNegOne()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}

TClass AWalkerSchedule::ms_oClass("AWalkerSchedule", &AEnemySchedule::ms_oClass,
                                  AWalkerSchedule::CreateTObject,
                                  AWalkerSchedule::CreateTObjectInPlace,
                                  AWalkerSchedule::InitialiseClass,
                                  AWalkerSchedule::DeinitialiseClass,
                                  0x10000, sizeof(AWalkerSchedule), 4);

TPString8Static s_strAWalkerScheduleL1CS2("L1_CS2");

AAIScheduleTable<5> g_oWalkerSchedules;
