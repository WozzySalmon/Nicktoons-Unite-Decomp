// Unit 0x7F11B4D0-0x7F11BE1C (to become game/ACalamitousSchedule.cpp):
// ACalamitousSchedule (include/game/ACalamitousSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has this header's strings
// after "bad_alloc", with no code in the unit that uses them.
#include "toshi/TRenderName.h"
#include "game/ACalamitousSchedule.h"
#include "game/AAIBehaviour.h"
#include "game/ANTWorldEntity.h"
#include "game/ACalamitous.h"
#include "game/ABossData.h"

// The task pairs of the schedules, in emission order.
extern const AAITask s_aStage1Tasks[5] = {
    {0xAD, 4.2f}, {0xAB, 2.0f}, {0xAB, 2.0f}, {0xAB, 2.0f}, {0xAC, 10.0f},
};
extern const AAITask s_aStage2Tasks[4] = {
    {0xAD, 4.2f}, {0xAB, 2.0f}, {0xAB, 2.0f}, {0xAC, 4.0f},
};
extern const AAITask s_aStage3Tasks[3] = {
    {0xAD, 4.2f}, {0xAB, 2.0f}, {0xAC, 4.0f},
};
extern const AAITask s_aStage4ATasks[3] = {
    {0xAD, 4.2f}, {0xAB, 2.0f}, {0xAB, 2.0f},
};
extern const AAITask s_aStage4BTasks[2] = {
    {0xAD, 4.2f}, {0xAC, 4.0f},
};
extern const AAITask s_aStunnedTasks[3] = {
    {0xB1, 0.0f}, {0xAE, 0.0f}, {0xAF, 0.0f},
};

extern const AAITask g_aCalamitousCycleTasks[];
extern const AAITask g_aCalamitousSummonTasks[];

// The interrupts the stages and the summon can be interrupted by.
static const TINT s_aiCalamitousTasks[3] = {0xA4, 0xA5, 0xA6};

// The table of schedule definitions at 0x80129E44.
extern AAIScheduleTable<8> g_oCalamitousSchedules;

TClass *ACalamitousSchedule::GetClass() const { return &ms_oClass; }
TObject *ACalamitousSchedule::CreateTObject() { return new ACalamitousSchedule(); }
TObject *ACalamitousSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACalamitousSchedule(); }

void ACalamitousSchedule::InitialiseClass()
{
    const void *pList = s_aiCalamitousTasks;
    g_oCalamitousSchedules.m_iFirstId = 0x9F;
    g_oCalamitousSchedules.Get(0x9F)->SetSchedule(0x9F, s_aStage1Tasks, 5, pList, 3, "Calamitous_Stage1");
    g_oCalamitousSchedules.Get(0xA0)->SetSchedule(0xA0, s_aStage2Tasks, 4, pList, 3, "Calamitous_Stage2");
    g_oCalamitousSchedules.Get(0xA1)->SetSchedule(0xA1, s_aStage3Tasks, 3, pList, 3, "Calamitous_Stage3");
    g_oCalamitousSchedules.Get(0xA2)->SetSchedule(0xA2, s_aStage4ATasks, 3, pList, 3, "Calamitous_Stage4A");
    g_oCalamitousSchedules.Get(0xA3)->SetSchedule(0xA3, s_aStage4BTasks, 2, pList, 3, "Calamitous_Stage4B");
    g_oCalamitousSchedules.Get(0xA4)->SetSchedule(0xA4, g_aCalamitousCycleTasks, 1, TNULL, 0, "Calamitous_Cycle");
    g_oCalamitousSchedules.Get(0xA5)->SetSchedule(0xA5, s_aStunnedTasks, 3, pList, 3, "Calamitous_Stunned");
    g_oCalamitousSchedules.Get(0xA6)->SetSchedule(0xA6, g_aCalamitousSummonTasks, 1, pList, 3, "Calamitous_Summon");
}

void ACalamitousSchedule::DeinitialiseClass() {}

ACalamitousSchedule::ACalamitousSchedule() {}

ACalamitousSchedule::~ACalamitousSchedule() {}

void ACalamitousSchedule::OnTaskFailed(TINT a_iTask)
{
    AEnemySchedule::OnTaskFailed(a_iTask);
}

void ACalamitousSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule)
{
    AEnemySchedule::OnTaskFinished(a_iTask, a_bEndSchedule);
}

TBOOL ACalamitousSchedule::StartTask(TINT a_iTask)
{
    switch (a_iTask) {
    case 0xae:
        if (m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, 0xae))
            break;
        m_pOwner->SetState(0xa2, -1.0f);
        break;
    case 0xad:
        if (m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, a_iTask))
            break;
        m_pOwner->SetState(0xa1, -1.0f);
        break;
    case 0xab:
        if (m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, 0xab))
            break;
        m_pOwner->SetState(0xa3, -1.0f);
        break;
    case 0xac:
        if (m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, 0xac))
            break;
        m_pOwner->SetState(0xa4, -1.0f);
        break;
    case 0xaf:
        if (m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, a_iTask))
            break;
        m_pOwner->SetState(0xa5, -1.0f);
        break;
    case 0xb0:
        if (m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, 0xb0))
            break;
        m_pOwner->SetState(0xa6, -1.0f);
        break;
    case 0xb1:
        if (m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, 0xb1))
            break;
        m_pOwner->SetState(0xa9, -1.0f);
        break;
    default:

        return AEnemySchedule::StartTask(a_iTask);
    }
    return TTRUE;
}

void ACalamitousSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 0xAB:
    case 0xAC: {
        if (((ACalamitous *)((TUINT8 *)m_pOwner - 0x10))->m_iStateFinished == 0) {
            TFLOAT f = m_pManager->GetTaskTimeLimit();
            if (f > 0.0f) {
                TFLOAT fTime = m_pManager->GetTaskTime();
                TFLOAT fLimit = m_pManager->GetTaskTimeLimit();
                if (fTime <= fLimit)
                    return;
            } else {
                return;
            }
        }
        OnTaskFinished(a_iTask, 0);
        return;
    }
    case 0xAE:
        if (((ACalamitous *)((TUINT8 *)m_pOwner - 0x10))->m_iStateFinished == 0)
            return;
        OnTaskFinished(a_iTask, 0);
        return;
    case 0xAF:
        if (m_pManager->m_fTaskTime > ABossData::ms_pSingleton->m_pTuning->m_fCalamitousTimeLimit)
            OnTaskFinished(0xAF, 0);
        return;
    case 0xF:
    case 0xAD:
    case 0xB0: {
        TFLOAT f = m_pManager->GetTaskTimeLimit();
        if (f > 0.0f) {
            TFLOAT fTime = m_pManager->GetTaskTime();
            TFLOAT fLimit = m_pManager->GetTaskTimeLimit();
            if (fTime > fLimit) {
                OnTaskFinished(a_iTask, 0);
                return;
            }
        }
        return;
    }
    case 0xB1:
        if (((ACalamitous *)((TUINT8 *)m_pOwner - 0x10))->HasReachedMoveStart() != 0)
            OnTaskFinished(0xB1, 0);
        return;
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
        return;
    }
}

TFLOAT ACalamitousSchedule::UnkStrippedConstant()
{
    return -1.0f;
}

void *ACalamitousSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oCalamitousSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oCalamitousSchedules.m_iFirstId + 8);
    if (bInRange)
        return g_oCalamitousSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TClass ACalamitousSchedule::ms_oClass("ACalamitousSchedule", &AEnemySchedule::ms_oClass,
                                      ACalamitousSchedule::CreateTObject,
                                      ACalamitousSchedule::CreateTObjectInPlace,
                                      ACalamitousSchedule::InitialiseClass,
                                      ACalamitousSchedule::DeinitialiseClass,
                                      0x10000, sizeof(ACalamitousSchedule), 4);

// The schedule definition table at 0x80129E44 (eight records).
AAIScheduleTable<8> g_oCalamitousSchedules;

// Declared at the top without a size: the code loads their full address.
extern const AAITask g_aCalamitousCycleTasks[1] = { {0xAD, 4.5f} };
extern const AAITask g_aCalamitousSummonTasks[1] = { {0xB0, 22.0f} };
