// Unit 0x7F11B4D0-0x7F11BE1C (to become game/ACalamitousSchedule.cpp):
// ACalamitousSchedule (include/game/ACalamitousSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has this header's strings
// after "bad_alloc", with no code in the unit that uses them.
#include "toshi/TRenderName.h"
#include "game/ACalamitousSchedule.h"
#include "game/AAIBehaviour.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk7F11BAB0.h"
#include "game/TUnk80195B1C.h"

// The task pairs of the schedules, in emission order.
extern const TUnk7F1C2378Pair s_aStage1Tasks[5] = {
    {0xAD, 4.2f}, {0xAB, 2.0f}, {0xAB, 2.0f}, {0xAB, 2.0f}, {0xAC, 10.0f},
};
extern const TUnk7F1C2378Pair s_aStage2Tasks[4] = {
    {0xAD, 4.2f}, {0xAB, 2.0f}, {0xAB, 2.0f}, {0xAC, 4.0f},
};
extern const TUnk7F1C2378Pair s_aStage3Tasks[3] = {
    {0xAD, 4.2f}, {0xAB, 2.0f}, {0xAC, 4.0f},
};
extern const TUnk7F1C2378Pair s_aStage4ATasks[3] = {
    {0xAD, 4.2f}, {0xAB, 2.0f}, {0xAB, 2.0f},
};
extern const TUnk7F1C2378Pair s_aStage4BTasks[2] = {
    {0xAD, 4.2f}, {0xAC, 4.0f},
};
extern const TUnk7F1C2378Pair s_aStunnedTasks[3] = {
    {0xB1, 0.0f}, {0xAE, 0.0f}, {0xAF, 0.0f},
};

extern const TUnk7F1C2378Pair lbl_80197EE0[] __asm__("lbl_80197EE0");
extern const TUnk7F1C2378Pair lbl_80197EE8[] __asm__("lbl_80197EE8");

// The interrupts the stages and the summon can be interrupted by.
static const TINT s_aiCalamitousTasks[3] = {0xA4, 0xA5, 0xA6};

// The table of schedule definitions at 0x80129E44.
extern TUnk7F1C27E4Table<8> g_oUnk80129E44;

TClass *ACalamitousSchedule::GetClass() const { return &ms_oClass; }
TObject *ACalamitousSchedule::CreateTObject() { return new ACalamitousSchedule(); }
TObject *ACalamitousSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACalamitousSchedule(); }

void ACalamitousSchedule::InitialiseClass()
{
    const void *pList = s_aiCalamitousTasks;
    g_oUnk80129E44.m_iUnk0 = 0x9F;
    g_oUnk80129E44.Get(0x9F)->SetSchedule(0x9F, s_aStage1Tasks, 5, pList, 3, "Calamitous_Stage1");
    g_oUnk80129E44.Get(0xA0)->SetSchedule(0xA0, s_aStage2Tasks, 4, pList, 3, "Calamitous_Stage2");
    g_oUnk80129E44.Get(0xA1)->SetSchedule(0xA1, s_aStage3Tasks, 3, pList, 3, "Calamitous_Stage3");
    g_oUnk80129E44.Get(0xA2)->SetSchedule(0xA2, s_aStage4ATasks, 3, pList, 3, "Calamitous_Stage4A");
    g_oUnk80129E44.Get(0xA3)->SetSchedule(0xA3, s_aStage4BTasks, 2, pList, 3, "Calamitous_Stage4B");
    g_oUnk80129E44.Get(0xA4)->SetSchedule(0xA4, lbl_80197EE0, 1, TNULL, 0, "Calamitous_Cycle");
    g_oUnk80129E44.Get(0xA5)->SetSchedule(0xA5, s_aStunnedTasks, 3, pList, 3, "Calamitous_Stunned");
    g_oUnk80129E44.Get(0xA6)->SetSchedule(0xA6, lbl_80197EE8, 1, pList, 3, "Calamitous_Summon");
}

void ACalamitousSchedule::DeinitialiseClass() {}

ACalamitousSchedule::ACalamitousSchedule() {}

ACalamitousSchedule::~ACalamitousSchedule() {}

void ACalamitousSchedule::OnTaskFailed(TINT a_iUnk)
{
    AEnemySchedule::OnTaskFailed(a_iUnk);
}

void ACalamitousSchedule::OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk)
{
    AEnemySchedule::OnTaskFinished(a_iUnk, a_bUnk);
}

TBOOL ACalamitousSchedule::StartTask(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0xae:
        if (m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, 0xae))
            break;
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0xa2, -1.0f);
        break;
    case 0xad:
        if (m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, a_iUnk))
            break;
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0xa1, -1.0f);
        break;
    case 0xab:
        if (m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, 0xab))
            break;
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0xa3, -1.0f);
        break;
    case 0xac:
        if (m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, 0xac))
            break;
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0xa4, -1.0f);
        break;
    case 0xaf:
        if (m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, a_iUnk))
            break;
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0xa5, -1.0f);
        break;
    case 0xb0:
        if (m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, 0xb0))
            break;
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0xa6, -1.0f);
        break;
    case 0xb1:
        if (m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, 0xb1))
            break;
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0xa9, -1.0f);
        break;
    default:

        return AEnemySchedule::StartTask(a_iUnk);
    }
    return TTRUE;
}

void ACalamitousSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0xAB:
    case 0xAC: {
        if (((TUnk7F11BAB0 *)m_pUnk0C)->m_pUnk850 == TNULL) {
            TFLOAT f = m_pUnk18->GetTaskTimeLimit();
            if (f > 0.0f) {
                TFLOAT fTime = m_pUnk18->GetTaskTime();
                TFLOAT fLimit = m_pUnk18->GetTaskTimeLimit();
                if (fTime <= fLimit)
                    return;
            } else {
                return;
            }
        }
        OnTaskFinished(a_iUnk, 0);
        return;
    }
    case 0xAE:
        if (((TUnk7F11BAB0 *)m_pUnk0C)->m_pUnk850 == TNULL)
            return;
        OnTaskFinished(a_iUnk, 0);
        return;
    case 0xAF:
        if (m_pUnk18->m_fUnkC > g_pUnk80195B1C->m_pUnkC->m_fUnk128)
            OnTaskFinished(0xAF, 0);
        return;
    case 0xF:
    case 0xAD:
    case 0xB0: {
        TFLOAT f = m_pUnk18->GetTaskTimeLimit();
        if (f > 0.0f) {
            TFLOAT fTime = m_pUnk18->GetTaskTime();
            TFLOAT fLimit = m_pUnk18->GetTaskTimeLimit();
            if (fTime > fLimit) {
                OnTaskFinished(a_iUnk, 0);
                return;
            }
        }
        return;
    }
    case 0xB1:
        if (((TUnk7F11BAB0 *)((TUINT8 *)m_pUnk0C - 0x10))->HasReachedMoveStart() != 0)
            OnTaskFinished(0xB1, 0);
        return;
    default:
        AEnemySchedule::UpdateTask(a_iUnk, a_fDeltaTime);
        return;
    }
}

TFLOAT ACalamitousSchedule::UnkStrippedConstant()
{
    return -1.0f;
}

void *ACalamitousSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk80129E44.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk80129E44.m_iUnk0 + 8);
    if (bInRange)
        return g_oUnk80129E44.Get(a_iUnk);
    return AEnemySchedule::GetScheduleData(a_iUnk);
}

TClass ACalamitousSchedule::ms_oClass("ACalamitousSchedule", &AEnemySchedule::ms_oClass,
                                      ACalamitousSchedule::CreateTObject,
                                      ACalamitousSchedule::CreateTObjectInPlace,
                                      ACalamitousSchedule::InitialiseClass,
                                      ACalamitousSchedule::DeinitialiseClass,
                                      0x10000, sizeof(ACalamitousSchedule), 4);

// The schedule definition table at 0x80129E44 (eight records).
TUnk7F1C27E4Table<8> g_oUnk80129E44;
