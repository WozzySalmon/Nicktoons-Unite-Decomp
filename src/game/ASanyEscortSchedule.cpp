// Unit 0x7F0B56B0-0x7F0B5D84: ASanyEscortSchedule
// (include/game/ASanyEscortSchedule.h).

#include <new>
#include "game/AAIDefaultSchedules.h"
#include "game/AAINavigator.h"
#include "game/AFriendEntity.h"
#include "game/ANTWorldEntity.h"
#include "game/ASandyBehaviourEscort.h"
#include "game/ASanyEscortSchedule.h"

// Tables in other units.
extern AAIScheduleTable<12> g_oDefaultSchedules __asm__("g_oDefaultSchedules");
extern AAIScheduleTable<1> g_oSandyEscortSchedules;
extern const AAITask g_aEscortFleeInterrupts[1] __asm__("g_aEscortFleeInterrupts");
extern const TINT g_aiEscortInterrupts[2] __asm__("g_aiEscortInterrupts");

// Stand-in for a removed inline member whose empty string stays in the
// original's .rodata right after "bad_alloc".
static TSTRIPPED const TCHAR *StrippedEmpty() { return ""; }

// The task list added by the constructor.
static const TINT s_aiConstructorTasks[3] = {0x79, 0x78, 7};

TClass *ASanyEscortSchedule::GetClass() const { return &ms_oClass; }
TObject *ASanyEscortSchedule::CreateTObject() { return new ASanyEscortSchedule(); }
TObject *ASanyEscortSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASanyEscortSchedule(); }

void ASanyEscortSchedule::InitialiseClass()
{
    // The tasks of the schedule "Sandy_Escort_Flee".
    static const AAITask s_aTasks[6] = {
        {9, 1.0f}, {0x90, 0.0f}, {4, 0.0f}, {0x91, 0.0f}, {4, 0.0f}, {0x92, 0.0f},
    };
    g_oSandyEscortSchedules.m_iFirstId = 0x79;
    g_oSandyEscortSchedules.Get(0x79)->SetSchedule(0x79, s_aTasks, 6, g_aEscortFleeInterrupts, 1, "Sandy_Escort_Flee");
}

void ASanyEscortSchedule::DeinitialiseClass() {}

ASanyEscortSchedule::ASanyEscortSchedule()
{
    AppendCustomInterruptToSchedule(0x77, s_aiConstructorTasks, 3);
    AppendCustomInterruptToSchedule(0x78, g_aiEscortInterrupts, 2);
}

void *ASanyEscortSchedule::GetScheduleData(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x77:
        return g_oDefaultSchedules.Get(3);
    case 0x78:
        return g_oDefaultSchedules.Get(1);
    }

    TBOOL bInRange = 0;
    if (a_iUnk >= g_oSandyEscortSchedules.m_iFirstId)
        bInRange = (a_iUnk < g_oSandyEscortSchedules.m_iFirstId + 1);
    if (bInRange)
        return g_oSandyEscortSchedules.Get(a_iUnk);
    return AAISchedule::GetScheduleData(a_iUnk);
}

TBOOL ASanyEscortSchedule::StartTask(TINT a_iUnk)
{
    TVector4 vec;
    AAIBehaviour *pUnk20 = m_pBehaviour;
    TBOOL bFound = 0;
    switch (a_iUnk) {
    case 0x90:
        bFound = ((ASandyBehaviourEscort *)pUnk20)->GetEscortGoal(vec);
        if (bFound != 0 && ((AAINavigator *)m_pNavigator)->BuildPath(vec, 0, 0.01f, 0) == 0)
            return TTRUE;
        return TFALSE;
    case 0x91:
        bFound = ((ASandyBehaviourEscort *)pUnk20)->GetPointOnPath(vec);
        if (bFound != 0 && ((AAINavigator *)m_pNavigator)->BuildPath(vec, 0, 0.01f, 0) == 0)
            return TTRUE;
        return TFALSE;
    case 0x92:
        ((ASandyBehaviourEscort *)pUnk20)->ResetPathProgress();
        return TTRUE;
    case 0x0F:
        ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
        ((AAINavigator *)m_pNavigator)->Stop(1);
        return TTRUE;
    case 0x10:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x83, -1.0f);
        return TTRUE;
    default:
        return AAISchedule::StartTask(a_iUnk);
    }
}

void ASanyEscortSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    AAIBehaviour *pUnk20 = m_pBehaviour;
    AFriendEntity *pFriend = 0;

    if (((TObject *)((TUINT8 *)m_pOwner + 0x18))->IsA(&AFriendEntity::ms_oClass) == TTRUE)
        pFriend = (AFriendEntity *)m_pOwner;

    switch (a_iUnk) {
    case 0x10:
        break;
    case 0x90:
        OnTaskFinished(0x90, 0);
        break;
    case 0x92:
        OnTaskFinished(0x92, 0);
        break;
    case 0x91:
        OnTaskFinished(0x91, 0);
        break;
    case 4: {
        TINT id = -1;
        if (m_pManager->m_ppTasks != TNULL)
            id = m_pManager->m_iSchedule;
        if (id == 0x77) {
            if (((ASandyBehaviourEscort *)pUnk20)->IsPlayerTooFar() != 0 &&
                ((ASandyBehaviourEscort *)pUnk20)->Unk7F0B558C() == 1) {
                StartSchedule(0x78);
                if (pFriend != 0)
                    pFriend->Unk148();
            } else {
                AAISchedule::UpdateTask(a_iUnk, a_fDeltaTime);
            }
        } else {
            AAISchedule::UpdateTask(4, a_fDeltaTime);
        }
        break;
    }
    case 0xF: {
        TINT id = -1;
        if (m_pManager->m_ppTasks != TNULL)
            id = m_pManager->m_iSchedule;
        if (id == 0x78) {
            if (((ASandyBehaviourEscort *)pUnk20)->Unk7F0B558C() == 0 &&
                ((ASandyBehaviourEscort *)pUnk20)->GetEscortFlag() == 0)
                OnTaskFinished(0xF, 0);
        } else {
            AAISchedule::UpdateTask(0xF, a_fDeltaTime);
        }
        break;
    }
    default:
        AAISchedule::UpdateTask(a_iUnk, a_fDeltaTime);
        break;
    }
}

void ASanyEscortSchedule::OnTaskFailed(TINT a_iUnk)
{
    if (a_iUnk == 4) {
        OnTaskFinished(4, 0);
        StartSchedule(0x78);
        static_cast<ASandyBehaviourEscort *>(m_pBehaviour)->m_fCountdown = 2.0f;
    }
    AAISchedule::OnTaskFailed(a_iUnk);
}

TClass ASanyEscortSchedule::ms_oClass("ASanyEscortSchedule", &AAISchedule::ms_oClass,
                                       ASanyEscortSchedule::CreateTObject,
                                       ASanyEscortSchedule::CreateTObjectInPlace,
                                       ASanyEscortSchedule::InitialiseClass,
                                       ASanyEscortSchedule::DeinitialiseClass,
                                       0x10000, sizeof(ASanyEscortSchedule), 4);

// Its constructor initialises the schedule id to -1; defined after the
// TClass so the static initialiser matches the original order.
AAIScheduleTable<1> g_oSandyEscortSchedules;
