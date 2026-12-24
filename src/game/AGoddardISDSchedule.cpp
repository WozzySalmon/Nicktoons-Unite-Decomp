// Unit 0x7F0EB25C-0x7F0EB888 (to be game/AGoddardISDSchedule.cpp):
// AGoddardISDSchedule (include/game/AGoddardISDSchedule.h).

#include <new>
// The original's .rodata has this header's two strings after "bad_alloc",
// with no code in the unit that uses them.
#include "toshi/TRenderName.h"
#include "game/AGoddardISDSchedule.h"

// The task ids registered by the constructor and by each schedule.
static const TINT s_aiGoddardTasks[9] = {
    4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};


TClass *AGoddardISDSchedule::GetClass() const { return &ms_oClass; }
TObject *AGoddardISDSchedule::CreateTObject() { return (TObject *)new AGoddardISDSchedule(); }
TObject *AGoddardISDSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGoddardISDSchedule(); }

AGoddardISDSchedule::AGoddardISDSchedule()
{
    AppendCustomInterruptToSchedule(1, s_aiGoddardTasks, 9);
}

void AGoddardISDSchedule::InitialiseClass()
{
    static const TUnk7F1C2378Pair s_aPulseTasks[4] = {
    {0x1A, 3.0f}, {0x21, 0.0f}, {0x71, 1.19f}, {0x1F, 0.0f},
};
    static const TUnk7F1C2378Pair s_aBeamTasks[4] = {
    {0x1A, 3.0f}, {0x21, 0.0f}, {0x72, 2.93f}, {0x1F, 0.0f},
};
    static const TUnk7F1C2378Pair s_aClawTasks[4] = {
    {0x1A, 3.0f}, {0x21, 0.0f}, {0x73, 0.87f}, {0x1F, 0.0f},
};
    static const TUnk7F1C2378Pair s_aSpawnTasks[3] = {
    {7, 0.0f}, {0x74, 0.01f}, {0x75, 1.5f},
};

    const void *pList = s_aiGoddardTasks;
    g_oUnk80128E84.m_iUnk0 = 0x4A;
    g_oUnk80128E84.Get(0x4B)->SetSchedule(0x4B, s_aPulseTasks, 4, pList, 9, "GoddardISD_PulseAttack");
    g_oUnk80128E84.Get(0x4C)->SetSchedule(0x4C, s_aBeamTasks, 4, pList, 9, "GoddardISD_BeamAttack");
    g_oUnk80128E84.Get(0x4D)->SetSchedule(0x4D, s_aClawTasks, 4, pList, 9, "GoddardISD_ClawAttack");
    g_oUnk80128E84.Get(0x4A)->SetSchedule(0x4A, s_aSpawnTasks, 3, pList, 9, "GoddardISD_Spawn");
}

void AGoddardISDSchedule::DeinitialiseClass() {}

TBOOL AGoddardISDSchedule::StartTask(TINT a_iUnk)
{
    m_pUnk18->m_fUnkC = 0.0f;
    switch (a_iUnk) {
    case 0x10:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
        return m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, a_iUnk);
    case 0xB:
        OnTaskFinished(0xB, 0);
        return TTRUE;
    default:
        return AEnemySchedule::StartTask(a_iUnk);
    }
}

void AGoddardISDSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0x10:
    case 0x71:
    case 0x73:
    case 0x74:
    case 0x75:
        if (IsTaskTimeUp())
            OnTaskFinished(a_iUnk, 0);
        return;
    case 0x72:
        if (IsTaskTimeUp())
            OnTaskFinished(0x72, 0);
        return;
    default:
        AEnemySchedule::UpdateTask(a_iUnk, a_fDeltaTime);
    }
}

void AGoddardISDSchedule::OnTaskFailed(TINT a_iUnk)
{
    if (a_iUnk == 0x72) {
        ANTCharEntity &oEntity = *static_cast<ANTCharEntity *>(static_cast<ANTWorldEntity *>(m_pUnk0C));
        static_cast<AGoddardISD &>(oEntity).StopBeam();
    }
    AEnemySchedule::OnTaskFailed(a_iUnk);
}

void AGoddardISDSchedule::OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk)
{
    switch (a_iUnk) {
    case 0x73: {
        ANTCharEntity &oEntity = *static_cast<ANTCharEntity *>(static_cast<ANTWorldEntity *>(m_pUnk0C));
        static_cast<AGoddardISD &>(oEntity).m_iUnk400 = 0;
        break;
    }
    case 0x10: {
        AGoddardISD *pEnemy = m_pUnk0C
            ? static_cast<AGoddardISD *>(static_cast<ANTCharEntity *>(static_cast<ANTWorldEntity *>(m_pUnk0C)))
            : TNULL;
        pEnemy->NotifyRemoved();
        break;
    }
    }
    AEnemySchedule::OnTaskFinished(a_iUnk, a_bUnk);
}

TFLOAT AGoddardISDSchedule::GetAttackWaitTime()
{
    TINT iState = ((ANTCharEntity *)m_pUnk0C)->m_iUnk174;
    switch (iState) {
    case 0x19:
        return g_pUnk80195B4C->m_pUnk4->m_afUnk0[0];
    case 0x17:
        return g_pUnk80195B4C->m_pUnk4->m_afUnk0[1];
    case 0x18:
        return g_pUnk80195B4C->m_pUnk4->m_afUnk0[2];
    default:
        return 0.5f;
    }
}

void *AGoddardISDSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk80128E84.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk80128E84.m_iUnk0 + 4);
    if (bInRange)
        return g_oUnk80128E84.Get(a_iUnk);
    return AEnemySchedule::GetScheduleData(a_iUnk);
}

TFLOAT AGoddardISDSchedule::StrippedNegOne() { return -1.0f; }
TFLOAT AGoddardISDSchedule::StrippedZero() { return 0.0f; }

TClass AGoddardISDSchedule::ms_oClass("AGoddardISDSchedule", &AEnemySchedule::ms_oClass,
                                       AGoddardISDSchedule::CreateTObject,
                                       AGoddardISDSchedule::CreateTObjectInPlace,
                                       AGoddardISDSchedule::InitialiseClass,
                                       AGoddardISDSchedule::DeinitialiseClass,
                                       0x10000, sizeof(AGoddardISDSchedule), 4);

TUnk7F1C27E4Table<4> g_oUnk80128E84;
