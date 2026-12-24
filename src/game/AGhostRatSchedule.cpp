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
#include "game/TUnk80195B40.h"
#include "toshi/TRandom.h"
#include "toshi/TVector4.h"

extern const TINT lbl_80197E4C __asm__("lbl_80197E4C");
extern const TUnk7F1C2378Pair lbl_80197E44[] __asm__("lbl_80197E44");

TClass *AGhostRatSchedule::GetClass() const { return &ms_oClass; }
TObject *AGhostRatSchedule::CreateTObject() { return new AGhostRatSchedule(); }
TObject *AGhostRatSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostRatSchedule(); }

AGhostRatSchedule::AGhostRatSchedule()
{
    AppendCustomInterruptToSchedule(1, &lbl_80197E4C, 1);
    AppendCustomInterruptToSchedule(4, &lbl_80197E4C, 1);
    AppendCustomInterruptToSchedule(0, &lbl_80197E4C, 1);
}

void *AGhostRatSchedule::Unk7F0F87D8()
{
    return (void *)((TUINT8 *)m_pUnk0C - 0x10);
}

void AGhostRatSchedule::InitialiseClass()
{
    // The task lists, in the original's .rodata order.
    static const TUnk7F1C2378Pair s_aIdleTasks[3] = {
        {0x6F, 0.0f}, {4, 0.0f}, {0x0F, 0.0f},
    };
    static const TUnk7F1C2378Pair s_aWanderTasks[2] = {
        {0x6C, 0.0f}, {4, 0.0f},
    };
    static const TUnk7F1C2378Pair s_aDeathTasks[3] = {
        {7, 0.0f}, {0x10, 1.33f}, {0x22, 1.5f},
    };
    static const TUnk7F1C2378Pair s_aHideTasks[3] = {
        {0x6D, 0.0f}, {4, 0.0f}, {0x6E, 0.0f},
    };
    g_oUnk80129390.m_iUnk0 = 0x5B;
    g_oUnk80129390.Get(0x5B)->Unk7F1C27E4(0x5B, lbl_80197E44, 1, &lbl_80197E4C, 1, "GhostRatSchedule_Idle");
    g_oUnk80129390.Get(0x5C)->Unk7F1C27E4(0x5C, s_aIdleTasks, 3, &lbl_80197E4C, 1, "GhostRatSchedule_Wander");
    g_oUnk80129390.Get(0x5D)->Unk7F1C27E4(0x5D, s_aWanderTasks, 2, &lbl_80197E4C, 1, "GhostRatSchedule_WanderBack");
    g_oUnk80129390.Get(0x5F)->Unk7F1C27E4(0x5F, s_aHideTasks, 3, &lbl_80197E4C, 1, "GhostRatSchedule_Hide");
    g_oUnk80129390.Get(0x5E)->Unk7F1C27E4(0x5E, s_aDeathTasks, 3, TNULL, 0, "GhostRatSchedule_Death");
}

void AGhostRatSchedule::DeinitialiseClass() {}

TBOOL AGhostRatSchedule::StartTask(TINT a_iUnk)
{
    TFLOAT fZero = 0.0f;
    m_pUnk18->m_fUnkC = fZero;
    switch (a_iUnk) {
    case 0x6C: {
        TVector4 oDir = ((ANTCharEntity *)m_pUnk0C)->GetFacing();
        oDir.Multiply(-3.0f);
        oDir.y = fZero;
        ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
        TVector4 oTarget = pEntity->m_vTranslation + oDir;
        return !((AAINavigator *)m_pUnk24)->BuildPath(oTarget, 0, 0.01f, 0);
    }
    case 0x6D:
        return !((AAINavigator *)m_pUnk24)->BuildPath(((AGhostRat *)Unk7F0F87D8())->m_pUnk400->m_vTranslation, 0,
                                                        ((AGhostRat *)Unk7F0F87D8())->m_pUnk400->m_fUnk80, 0);
    case 0x6E:
        ((AGhostRat *)Unk7F0F87D8())->Unk7F0F7F00();
        return TTRUE;
    case 0x6F: {
        m_fUnk5C = g_pUnk80195B40->m_fUnk10;
        ((ANTWorldEntity *)m_pUnk0C)->SetState(1, -1.0f);
        return !((AAINavigator *)m_pUnk24)
                    ->BuildPath(((AAIBehaviour *)m_pUnk20)->GetWanderPosition(g_pUnk80195B40->m_fUnk14), 0, 0.01f, 0);
    }
    case 0x0F: {
        m_fUnk58 = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(g_pUnk80195B40->m_fUnk1C, g_pUnk80195B40->m_fUnk20);
        ((ANTCharEntity *)((TUINT8 *)Unk7F0F87D8() + 0x10))->Unk7F07F5BC(0);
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
        m_fUnk5C -= a_fDeltaTime;
        if (m_fUnk5C <= 0.0f) {
            if (((AAINavigator *)m_pUnk24)
                    ->BuildPath(((AAIBehaviour *)m_pUnk20)->GetWanderPosition(g_pUnk80195B40->m_fUnk14), 0, 0.01f, 0))
                OnTaskFinished(0x6F, TFALSE);
            else
                m_fUnk5C = g_pUnk80195B40->m_fUnk10;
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
        if (m_pUnk18->Unk7F0E8424() == 0.0f) {
            m_fUnk58 -= a_fDeltaTime;
            if (m_fUnk58 > 0.0f)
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
        TUINT32 uiRat = (TUINT32)Unk7F0F87D8() + 0x10;
        ((ANTCharEntity *)uiRat)->Unk7F07F5BC(1);
    }
    AEnemySchedule::OnTaskFinished(a_iUnk, a_bUnk);
}

void *AGhostRatSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk80129390.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk80129390.m_iUnk0 + 5);
    if (bInRange)
        return g_oUnk80129390.Get(a_iUnk);
    return AEnemySchedule::GetScheduleData(a_iUnk);
}

TClass AGhostRatSchedule::ms_oClass("AGhostRatSchedule", &AEnemySchedule::ms_oClass,
                                     AGhostRatSchedule::CreateTObject,
                                     AGhostRatSchedule::CreateTObjectInPlace,
                                     AGhostRatSchedule::InitialiseClass,
                                     AGhostRatSchedule::DeinitialiseClass, 0x10000,
                                     sizeof(AGhostRatSchedule), 4);

TUnk7F1C27E4Table<6> g_oUnk80129390;

// Stand-in for an inline member removed by the original linker: it leaves
// the -1.0f after UpdateTask's 0.01f in this unit's .rodata (TSTRIPPED).
TFLOAT AGhostRatSchedule::StrippedConstant()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}
