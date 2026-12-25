// Unit 0x7F0F86F8-0x7F0F8F28 (will be game/AGhostRatSchedule.cpp):
// AGhostRatSchedule (include/game/AGhostRatSchedule.h).

#include <new>
// The original's .rodata has TRenderName's two strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AGhostRatSchedule.h"
#include "game/AAINavigator.h"
#include "game/AAIBehaviour.h"
#include "game/ANTCharEntity.h"
#include "game/ARandom.h"
#include "game/AGhostRatData.h"
#include "toshi/TRandom.h"
#include "toshi/TVector4.h"

extern const TINT g_iGhostRatInterrupt __asm__("g_iGhostRatInterrupt");
extern const AAITask g_aGhostRatIdleTasks[] __asm__("g_aGhostRatIdleTasks");

TClass *AGhostRatSchedule::GetClass() const { return &ms_oClass; }
TObject *AGhostRatSchedule::CreateTObject() { return new AGhostRatSchedule(); }
TObject *AGhostRatSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostRatSchedule(); }

AGhostRatSchedule::AGhostRatSchedule()
{
    AppendCustomInterruptToSchedule(1, &g_iGhostRatInterrupt, 1);
    AppendCustomInterruptToSchedule(4, &g_iGhostRatInterrupt, 1);
    AppendCustomInterruptToSchedule(0, &g_iGhostRatInterrupt, 1);
}

void *AGhostRatSchedule::GetRat()
{
    return (void *)((TUINT8 *)m_pOwner - 0x10);
}

void AGhostRatSchedule::InitialiseClass()
{
    // The task lists, in the original's .rodata order.
    static const AAITask s_aIdleTasks[3] = {
        {0x6F, 0.0f}, {4, 0.0f}, {0x0F, 0.0f},
    };
    static const AAITask s_aWanderTasks[2] = {
        {0x6C, 0.0f}, {4, 0.0f},
    };
    static const AAITask s_aDeathTasks[3] = {
        {7, 0.0f}, {0x10, 1.33f}, {0x22, 1.5f},
    };
    static const AAITask s_aHideTasks[3] = {
        {0x6D, 0.0f}, {4, 0.0f}, {0x6E, 0.0f},
    };
    g_oGhostRatSchedules.m_iFirstId = 0x5B;
    g_oGhostRatSchedules.Get(0x5B)->SetSchedule(0x5B, g_aGhostRatIdleTasks, 1, &g_iGhostRatInterrupt, 1, "GhostRatSchedule_Idle");
    g_oGhostRatSchedules.Get(0x5C)->SetSchedule(0x5C, s_aIdleTasks, 3, &g_iGhostRatInterrupt, 1, "GhostRatSchedule_Wander");
    g_oGhostRatSchedules.Get(0x5D)->SetSchedule(0x5D, s_aWanderTasks, 2, &g_iGhostRatInterrupt, 1, "GhostRatSchedule_WanderBack");
    g_oGhostRatSchedules.Get(0x5F)->SetSchedule(0x5F, s_aHideTasks, 3, &g_iGhostRatInterrupt, 1, "GhostRatSchedule_Hide");
    g_oGhostRatSchedules.Get(0x5E)->SetSchedule(0x5E, s_aDeathTasks, 3, TNULL, 0, "GhostRatSchedule_Death");
}

void AGhostRatSchedule::DeinitialiseClass() {}

TBOOL AGhostRatSchedule::StartTask(TINT a_iUnk)
{
    TFLOAT fZero = 0.0f;
    m_pManager->m_fTaskTime = fZero;
    switch (a_iUnk) {
    case 0x6C: {
        TVector4 oDir = ((ANTCharEntity *)m_pOwner)->GetFacing();
        oDir.Multiply(-3.0f);
        oDir.y = fZero;
        ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pOwner;
        TVector4 oTarget = pEntity->m_vTranslation + oDir;
        return !((AAINavigator *)m_pNavigator)->BuildPath(oTarget, 0, 0.01f, 0);
    }
    case 0x6D:
        return !((AAINavigator *)m_pNavigator)->BuildPath(((AGhostRat *)GetRat())->m_pChased->m_vTranslation, 0,
                                                        ((AGhostRat *)GetRat())->m_pChased->m_fEntityRadius, 0);
    case 0x6E:
        ((AGhostRat *)GetRat())->Disappear();
        return TTRUE;
    case 0x6F: {
        m_fWanderRepathTime = g_pGhostRatData->m_fWanderRepathTime;
        ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
        return !((AAINavigator *)m_pNavigator)
                    ->BuildPath(((AAIBehaviour *)m_pBehaviour)->GetWanderPosition(g_pGhostRatData->m_fWanderRadius), 0, 0.01f, 0);
    }
    case 0x0F: {
        m_fHiddenTimeLeft = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(g_pGhostRatData->m_fMinHiddenTime, g_pGhostRatData->m_fMaxHiddenTime);
        ((ANTCharEntity *)((TUINT8 *)GetRat() + 0x10))->SetPhasedOut(0);
        break;
    }
    default:
        break;
    }
    return AEnemySchedule::StartTask(a_iUnk);
}

void AGhostRatSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0x6F:
        m_fWanderRepathTime -= a_fDeltaTime;
        if (m_fWanderRepathTime <= 0.0f) {
            if (((AAINavigator *)m_pNavigator)
                    ->BuildPath(((AAIBehaviour *)m_pBehaviour)->GetWanderPosition(g_pGhostRatData->m_fWanderRadius), 0, 0.01f, 0))
                OnTaskFinished(0x6F, TFALSE);
            else
                m_fWanderRepathTime = g_pGhostRatData->m_fWanderRepathTime;
        } else {
            UpdateMoveTask(a_fDeltaTime);
        }
        return;
    case 0x6C:
    case 0x6D:
    case 0x6E:
        OnTaskFinished(a_iUnk, TFALSE);
        return;
    case 0x0F:
        if (m_pManager->GetTaskTimeLimit() == 0.0f) {
            m_fHiddenTimeLeft -= a_fDeltaTime;
            if (m_fHiddenTimeLeft > 0.0f)
                return;
            OnTaskFinished(a_iUnk, TFALSE);
            return;
        }
        AEnemySchedule::UpdateTask(a_iUnk, a_fDeltaTime);
        return;
    default:
        AEnemySchedule::UpdateTask(a_iUnk, a_fDeltaTime);
        return;
    }
}

void AGhostRatSchedule::OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk)
{
    if (a_iUnk == 0x0F) {
        TUINT32 uiRat = (TUINT32)GetRat() + 0x10;
        ((ANTCharEntity *)uiRat)->SetPhasedOut(1);
    }
    AEnemySchedule::OnTaskFinished(a_iUnk, a_bUnk);
}

void *AGhostRatSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oGhostRatSchedules.m_iFirstId)
        bInRange = (a_iUnk < g_oGhostRatSchedules.m_iFirstId + 5);
    if (bInRange)
        return g_oGhostRatSchedules.Get(a_iUnk);
    return AEnemySchedule::GetScheduleData(a_iUnk);
}

TClass AGhostRatSchedule::ms_oClass("AGhostRatSchedule", &AEnemySchedule::ms_oClass,
                                     AGhostRatSchedule::CreateTObject,
                                     AGhostRatSchedule::CreateTObjectInPlace,
                                     AGhostRatSchedule::InitialiseClass,
                                     AGhostRatSchedule::DeinitialiseClass, 0x10000,
                                     sizeof(AGhostRatSchedule), 4);

AAIScheduleTable<6> g_oGhostRatSchedules;

// Stand-in for an inline member removed by the original linker: it leaves
// the -1.0f after UpdateTask's 0.01f in this unit's .rodata (TSTRIPPED).
TFLOAT AGhostRatSchedule::StrippedConstant()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}
