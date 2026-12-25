// Unit 0x7F1A75F0-0x7F1A8090 (to be game/AZombieSchedule.cpp):
// AZombieSchedule (include/game/AZombieSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its string after
// "bad_alloc", so the file includes the header that emits it.
#include "toshi/TRenderName.h"
#include "game/AAINavigator.h"
#include "game/AAIBehaviour.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/AZombieBase.h"
#include "game/AZombieSchedule.h"

// Interrupt lists built by other units, in .sdata2.
extern const TINT g_aiZombieInterrupts[2] __asm__("g_aiZombieInterrupts");
extern const TINT g_iZombieStunnedInterrupt __asm__("g_iZombieStunnedInterrupt");

// The task lists, in the order they appear in the original's .rodata.
extern const AAITask s_aAZombieScheduleWanderTasks[3] = {
    {0, 0.0f}, {4, 0.0f}, {0xF, 0.0f},
};
extern const AAITask s_aAZombieScheduleRecoilTasks[2] = {
    {7, 0.0f}, {9, 1.47f},
};
extern const AAITask s_aAZombieScheduleExorcisedTasks[5] = {
    {7, 0.0f}, {9, 1.47f}, {0, 0.0f}, {4, 0.0f}, {0x97, 5.17f},
};
extern const AAITask s_aAZombieScheduleCowerTasks[3] = {
    {0, 0.0f}, {4, 0.0f}, {0x97, 5.17f},
};
extern const AAITask s_aAZombieScheduleSummonTasks[5] = {
    {0, 0.0f}, {4, 0.0f}, {0x21, 0.0f}, {0x98, 2.63f}, {0xF, 0.0f},
};
extern const AAITask s_aAZombieScheduleRubEyesTasks[2] = {
    {7, 0.0f}, {0x96, 2.98f},
};
extern const AAITask s_aAZombieScheduleScratchHeadTasks[2] = {
    {7, 0.0f}, {0x95, 3.17f},
};
extern const AAITask s_aAZombieScheduleStunnedTasks[3] = {
    {7, 0.0f}, {9, 1.04f}, {0x26, 0.0f},
};

TClass *AZombieSchedule::GetClass() const { return &ms_oClass; }
TObject *AZombieSchedule::CreateTObject() { return new AZombieSchedule(); }
TObject *AZombieSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AZombieSchedule(); }

AZombieSchedule::AZombieSchedule()
{
    AppendCustomInterruptToSchedule(1, g_aiZombieInterrupts, 2);
    AppendCustomInterruptToSchedule(0, g_aiZombieInterrupts, 2);
    AppendCustomInterruptToSchedule(0xD, g_aiZombieInterrupts, 2);
    AppendCustomInterruptToSchedule(0xE, g_aiZombieInterrupts, 2);
}

void *AZombieSchedule::GetZombie() { return m_pOwner; }

AAIBehaviour *AZombieSchedule::GetBehaviour() { return m_pBehaviour; }

void AZombieSchedule::InitialiseClass()
{
    g_oZombieSchedules.m_iFirstId = 0x7F;
    g_oZombieSchedules.Get(0x7F)->SetSchedule(0x7F, s_aAZombieScheduleRecoilTasks, 2, g_aiZombieInterrupts, 2, "ZombieSchedule_Recoil");
    g_oZombieSchedules.Get(0x80)->SetSchedule(0x80, s_aAZombieScheduleExorcisedTasks, 5, g_aiZombieInterrupts, 2, "ZombieSchedule_Exorcised");
    g_oZombieSchedules.Get(0x81)->SetSchedule(0x81, s_aAZombieScheduleWanderTasks, 3, g_aiZombieInterrupts, 2, "ZombieSchedule_Wander");
    g_oZombieSchedules.Get(0x82)->SetSchedule(0x82, s_aAZombieScheduleRubEyesTasks, 2, g_aiZombieInterrupts, 2, "ZombieSchedule_RubEyes");
    g_oZombieSchedules.Get(0x83)->SetSchedule(0x83, s_aAZombieScheduleScratchHeadTasks, 2, g_aiZombieInterrupts, 2, "ZombieSchedule_ScratchHead");
    g_oZombieSchedules.Get(0x84)->SetSchedule(0x84, s_aAZombieScheduleCowerTasks, 3, g_aiZombieInterrupts, 2, "ZombieSchedule_Cower");
    g_oZombieSchedules.Get(0x85)->SetSchedule(0x85, s_aAZombieScheduleSummonTasks, 5, g_aiZombieInterrupts, 2, "ZombieSchedule_Summon");
    g_oZombieSchedules.Get(0x86)->SetSchedule(0x86, s_aAZombieScheduleStunnedTasks, 3, &g_iZombieStunnedInterrupt, 1, "ZombieSchedule_Stunned");
}

void AZombieSchedule::DeinitialiseClass() {}

TBOOL AZombieSchedule::StartTask(TINT a_iUnk)
{
    m_pManager->m_fTaskTime = 0.0f;
    switch (a_iUnk) {
    case 0x95:
    case 0x96:
    case 0x97: {
        return m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, a_iUnk);
    }
    case 0x26: {
        ((AZombieBase *)GetZombie())->SetStunned(1);
        return m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, 0x26);
    }
    case 0x21: {
        if (GetBehaviour()->GetSelectedEnemy() != TNULL) {
            ANTWorldEntity *pTarget = (ANTWorldEntity *)GetBehaviour()->GetSelectedEnemy();
            TVector4 v = pTarget->m_vTranslation - ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
            v.NormaliseXZ();
            ((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->SetFacing(v);
        }
        return TTRUE;
    }
    case 0x98: {
        if (((AZombieBase *)GetZombie())->IsSummonSpaceFree())
            return m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, 0x98);
        return 0;
    }
    case 0xF: {
        TFLOAT fMin = 2.0f;
        TFLOAT fMax = 5.0f;
        m_fDelay = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        return m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks != TNULL ? m_pManager->m_iSchedule : -1, a_iUnk);
    }
    case 0: {
        // DEADLOCAL: the original's goal is at 0x18 in the frame and nothing
        // touches the 16 bytes at 0x8 here; the type and name are guesses.
        TVector4 vUnused;
        TVector4 vGoal = m_pBehaviour->GetWanderPosition(3.5f);
        return !((AAINavigator *)m_pNavigator)->BuildPath(vGoal, 0, 0.01f, 0);
    }
    case 4: {
        if (m_pManager->GetSchedule() == 0x80) {
            ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
            return TTRUE;
        }
        return m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 4);
    }
    default:
        return AAISchedule::StartTask(a_iUnk);
    }
}

void AZombieSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0xF:
        if (m_fDelay < m_pManager->m_fTaskTime)
            FinishTask(0xF);
        return;
    case 9:
    case 0x95:
    case 0x96:
    case 0x97:
    case 0x98: {
        TFLOAT fTask = m_pManager->GetTaskTimeLimit();
        TFLOAT fZero = 0.0f;
        if (fTask > fZero) {
            TFLOAT fTime = m_pManager->m_fTaskTime;
            if (fTime > m_pManager->GetTaskTimeLimit())
                FinishTask(a_iUnk);
        }
        return;
    }
    case 0x21:
        FinishTask(0x21);
        return;
    case 0x26:
        if (((AZombieBase *)GetZombie())->m_iStunned == 0
            && ((ANTWorldEntity *)m_pOwner)->GetState() != 3)
            FinishTask(0x26);
        return;
    default:
        AAISchedule::UpdateTask(a_iUnk, a_fDeltaTime);
    }
}

void AZombieSchedule::OnTaskFailed(TINT a_iUnk)
{
    if (a_iUnk == 0x26)
        ((AZombieBase *)GetZombie())->SetStunned(0);
    AAISchedule::OnTaskFailed(a_iUnk);
}

void AZombieSchedule::FinishTask(TINT a_iUnk)
{
    if (a_iUnk == 0x26)
        ((AZombieBase *)GetZombie())->SetStunned(0);
    AAISchedule::OnTaskFinished(a_iUnk, 0);
}

void *AZombieSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oZombieSchedules.m_iFirstId)
        bInRange = (a_iUnk < g_oZombieSchedules.m_iFirstId + 8);
    if (bInRange)
        return g_oZombieSchedules.Get(a_iUnk);
    return AAISchedule::GetScheduleData(a_iUnk);
}

TFLOAT AZombieSchedule::StrippedNegOne() { return -1.0f; }

TClass AZombieSchedule::ms_oClass("AZombieSchedule", &AAISchedule::ms_oClass,
                                  AZombieSchedule::CreateTObject,
                                  AZombieSchedule::CreateTObjectInPlace,
                                  AZombieSchedule::InitialiseClass,
                                  AZombieSchedule::DeinitialiseClass,
                                  0x10000, sizeof(AZombieSchedule), 4);

AAIScheduleTable<8> g_oZombieSchedules;
