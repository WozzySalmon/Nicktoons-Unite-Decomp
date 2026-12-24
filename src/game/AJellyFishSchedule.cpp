// Unit 0x7F0D5A14-0x7F0D6434 (was game/Unk7F0D5A14.cpp):
// AJellyFishSchedule (include/game/AJellyFishSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or
// a header that does.
#include "toshi/TRenderName.h"
#include "game/AJellyFishSchedule.h"
#include "game/AJellyFish.h"
#include "game/AAIBehaviour.h"
#include "game/TUnk8019599C.h"
#include "toshi/TVector4.h"

// A task list built by another unit, used as the task override list of two
// of this unit's schedules.
extern const TUnk7F1C2378Pair lbl_80197DF0 __asm__("lbl_80197DF0");

// The int tables after the class name: the schedule lists of the first two
// schedules, then the five-entry list (the constructor's and
// MoveToEntity's) and MoveTo's four-entry list.
static const TINT s_aiAJellyFishScheduleTasks[3] = { 0x2B, 0x2A, 0x29 };
static const TINT s_aiAJellyFishScheduleMoveToEntityTasks[5] = { 0x2A, 0x2B, 0x29, 0x2E, 0x2D };
static const TINT s_aiAJellyFishScheduleMoveToTasks[4] = { 0x2A, 0x2B, 0x29, 0x2E };

TClass *AJellyFishSchedule::GetClass() const { return &ms_oClass; }
TObject *AJellyFishSchedule::CreateTObject() { return new AJellyFishSchedule(); }
TObject *AJellyFishSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishSchedule(); }

AJellyFishSchedule::AJellyFishSchedule()
{
    AppendCustomInterruptToSchedule(1, s_aiAJellyFishScheduleMoveToEntityTasks, 5);
}

void AJellyFishSchedule::ResetComponent()
{
    m_pUnk20 = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAIBehaviour>();
    m_iUnk1C = 0;
}

void AJellyFishSchedule::InitialiseClass()
{
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleZapTasks[2] = { {7, 0.0f}, {0x3D, 0.4f} };
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleRecoilTasks[2] = { {7, 0.0f}, {9, 0.7f} };
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleStunTasks[6] = {
        {7, 0.0f}, {0x3E, 2.3f}, {0x3F, 8.0f}, {0x40, 1.5f}, {0x41, 1.5f}, {0x45, 0.2f},
    };
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleTrampolineTasks[6] = {
        {7, 0.0f}, {0x44, 0.2f}, {0x3F, 3.0f}, {0x40, 1.5f}, {0x41, 1.5f}, {0x45, 0.2f},
    };
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleMoveTasks[2] = { {0x42, 0.0f}, {0x43, 0.0f} };
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleMoveEntityTasks[3] = {
        {0x42, 0.0f}, {0x43, 0.0f}, {0x0F, 10.0f},
    };

    const void *pList = s_aiAJellyFishScheduleTasks;
    g_oUnk801286BC.m_iUnk0 = 0x29;
    g_oUnk801286BC.Get(0x29)->SetSchedule(0x29, s_aAJellyFishScheduleZapTasks, 2, pList, 3, "JellySchedule_ZapAttack");
    g_oUnk801286BC.Get(0x2A)->SetSchedule(0x2A, s_aAJellyFishScheduleRecoilTasks, 2, pList, 3, "JellySchedule_Recoil");
    g_oUnk801286BC.Get(0x2B)->SetSchedule(0x2B, s_aAJellyFishScheduleStunTasks, 6, &lbl_80197DF0, 1, "JellySchedule_Stun");
    g_oUnk801286BC.Get(0x2C)->SetSchedule(0x2C, s_aAJellyFishScheduleTrampolineTasks, 6, &lbl_80197DF0, 1, "JellySchedule_Trampoline");
    g_oUnk801286BC.Get(0x2D)->SetSchedule(0x2D, s_aAJellyFishScheduleMoveTasks, 2, s_aiAJellyFishScheduleMoveToTasks, 4, "JELLYSCHEDULE_MoveTo");
    g_oUnk801286BC.Get(0x2E)->SetSchedule(0x2E, s_aAJellyFishScheduleMoveEntityTasks, 3, s_aiAJellyFishScheduleMoveToEntityTasks, 5, "JELLYSCHEDULE_MoveToEntity");
}

void AJellyFishSchedule::DeinitialiseClass() {}

AJellyFish *AJellyFishSchedule::GetJellyFish() const
{
    return (AJellyFish *)m_pUnk0C;
}

TBOOL AJellyFishSchedule::StartTask(TINT a_iUnk)
{
    m_pUnk18->m_fUnkC = 0.0f;

    switch (a_iUnk) {
    case 0x3D:
        GetJellyFish()->SetStage(0);
        ((AJellyFish *)m_pUnk0C)->SetState(0x2D, -1.0f);
        return TTRUE;
    case 0x3E:
        GetJellyFish()->SetStage(1);
        ((AJellyFish *)m_pUnk0C)->SetState(0x2E, -1.0f);
        return TTRUE;
    case 0x3F:
        GetJellyFish()->SetStage(2);
        ((AJellyFish *)m_pUnk0C)->SetState(2, -1.0f);
        return TTRUE;
    case 0x40:
        GetJellyFish()->SetStage(4);
        ((AJellyFish *)m_pUnk0C)->SetState(2, -1.0f);
        return TTRUE;
    case 0x41:
        GetJellyFish()->SetStage(3);
        ((AJellyFish *)m_pUnk0C)->SetState(2, -1.0f);
        return TTRUE;
    case 0x45:
        GetJellyFish()->SetStage(5);
        ((AJellyFish *)m_pUnk0C)->SetState(0x2F, -1.0f);
        return TTRUE;
    case 0x44:
        ((AJellyFish *)m_pUnk0C)->SetState(0x30, -1.0f);
        return TTRUE;
    case 0x42:
        return GetJellyFish()->ChooseDestination();
    case 0x43: {
        GetJellyFish()->ChooseDestination();
        TVector4 oOut;
        TVector4 oFrom = ((AJellyFish *)m_pUnk0C)->m_vTranslation;
        TVector4 oTo = GetJellyFish()->m_oUnk1C0;
        GetJellyFish()->StartMove(oFrom, oTo, oOut);
        if (m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, 0x43) == TFALSE)
            ((AJellyFish *)m_pUnk0C)->SetState(0x31, -1.0f);
        return TTRUE;
    }
    case 0x07:
        GetJellyFish()->EndMove(0);
        return TTRUE;
    case 0x0F:
        ((AJellyFish *)m_pUnk0C)->SetState(2, -1.0f);
        return TTRUE;
    default:
        return AAISchedule::StartTask(a_iUnk);
    }
}

void AJellyFishSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0x09:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x44:
    case 0x45:
        if (m_pUnk18->GetTaskTimeLimit() > 0.0f && m_pUnk18->GetTaskTime() > m_pUnk18->GetTaskTimeLimit())
            OnTaskFinished(a_iUnk, TFALSE);
        break;
    case 0x42:
        OnTaskFinished(a_iUnk, TFALSE);
        break;
    case 0x0F:
        if (m_pUnk18->m_fUnkC >= TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk94)
            OnTaskFinished(0x0F, TFALSE);
        break;
    case 0x43:
        if (TVector4::VEC_ZERO.IsEqual(GetJellyFish()->GetUnk1C0())) {
            OnTaskFailed(0x43);
        } else if (TVector4::DistanceSq(((AJellyFish *)m_pUnk0C)->m_vTranslation, GetJellyFish()->GetUnk1C0()) <= 0.01f) {
            OnTaskFinished(0x43, TFALSE);
        }
        break;
    default:
        AAISchedule::UpdateTask(a_iUnk, a_fDeltaTime);
        break;
    }
}

// Stand-in for a removed function whose -1.0f constant stays in the
// original's .rodata after this function's constants.
static TSTRIPPED TFLOAT StrippedNegOne() { return -1.0f; }

void AJellyFishSchedule::OnTaskFailed(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x42:
    case 0x45:
        return;
    default:
        AAISchedule::OnTaskFailed(a_iUnk);
    }
}

void AJellyFishSchedule::OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk)
{
    if (a_iUnk != 0x43) {
        if (a_iUnk > 0x43) {
            if (a_iUnk == 0x44) {
            } else if (a_iUnk == 0x45) {
                GetJellyFish()->SetStage(0);
            }
        }
    } else {
        GetJellyFish()->EndMove(1);
    }
    AAISchedule::OnTaskFinished(a_iUnk, a_bUnk);
}

void *AJellyFishSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = TFALSE;
    if (a_iUnk >= g_oUnk801286BC.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk801286BC.m_iUnk0 + 6);
    if (bInRange)
        return g_oUnk801286BC.Get(a_iUnk);
    return AAISchedule::GetScheduleData(a_iUnk);
}

TClass AJellyFishSchedule::ms_oClass("AJellyFishSchedule", &AAISchedule::ms_oClass,
                                     AJellyFishSchedule::CreateTObject,
                                     AJellyFishSchedule::CreateTObjectInPlace,
                                     AJellyFishSchedule::InitialiseClass,
                                     AJellyFishSchedule::DeinitialiseClass,
                                     0x10000, sizeof(AJellyFishSchedule), 4);

TUnk7F1C27E4Table<6> g_oUnk801286BC;
