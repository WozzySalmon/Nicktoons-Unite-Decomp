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
extern const TINT lbl_801981A4[2] __asm__("lbl_801981A4");
extern const TINT lbl_801981AC __asm__("lbl_801981AC");

// The task lists, in the order they appear in the original's .rodata.
extern const TUnk7F1C2378Pair s_aAZombieScheduleWanderTasks[3] = {
    {0, 0.0f}, {4, 0.0f}, {0xF, 0.0f},
};
extern const TUnk7F1C2378Pair s_aAZombieScheduleRecoilTasks[2] = {
    {7, 0.0f}, {9, 1.47f},
};
extern const TUnk7F1C2378Pair s_aAZombieScheduleExorcisedTasks[5] = {
    {7, 0.0f}, {9, 1.47f}, {0, 0.0f}, {4, 0.0f}, {0x97, 5.17f},
};
extern const TUnk7F1C2378Pair s_aAZombieScheduleCowerTasks[3] = {
    {0, 0.0f}, {4, 0.0f}, {0x97, 5.17f},
};
extern const TUnk7F1C2378Pair s_aAZombieScheduleSummonTasks[5] = {
    {0, 0.0f}, {4, 0.0f}, {0x21, 0.0f}, {0x98, 2.63f}, {0xF, 0.0f},
};
extern const TUnk7F1C2378Pair s_aAZombieScheduleRubEyesTasks[2] = {
    {7, 0.0f}, {0x96, 2.98f},
};
extern const TUnk7F1C2378Pair s_aAZombieScheduleScratchHeadTasks[2] = {
    {7, 0.0f}, {0x95, 3.17f},
};
extern const TUnk7F1C2378Pair s_aAZombieScheduleStunnedTasks[3] = {
    {7, 0.0f}, {9, 1.04f}, {0x26, 0.0f},
};

TClass *AZombieSchedule::GetClass() const { return &ms_oClass; }
TObject *AZombieSchedule::CreateTObject() { return new AZombieSchedule(); }
TObject *AZombieSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AZombieSchedule(); }

AZombieSchedule::AZombieSchedule()
{
    AppendCustomInterruptToSchedule(1, lbl_801981A4, 2);
    AppendCustomInterruptToSchedule(0, lbl_801981A4, 2);
    AppendCustomInterruptToSchedule(0xD, lbl_801981A4, 2);
    AppendCustomInterruptToSchedule(0xE, lbl_801981A4, 2);
}

void *AZombieSchedule::Unk7F1A76E4() { return m_pUnk0C; }

AAIBehaviour *AZombieSchedule::GetBehaviour() { return m_pUnk20; }

void AZombieSchedule::InitialiseClass()
{
    g_oUnk8012C6D8.m_iUnk0 = 0x7F;
    g_oUnk8012C6D8.Get(0x7F)->Unk7F1C27E4(0x7F, s_aAZombieScheduleRecoilTasks, 2, lbl_801981A4, 2, "ZombieSchedule_Recoil");
    g_oUnk8012C6D8.Get(0x80)->Unk7F1C27E4(0x80, s_aAZombieScheduleExorcisedTasks, 5, lbl_801981A4, 2, "ZombieSchedule_Exorcised");
    g_oUnk8012C6D8.Get(0x81)->Unk7F1C27E4(0x81, s_aAZombieScheduleWanderTasks, 3, lbl_801981A4, 2, "ZombieSchedule_Wander");
    g_oUnk8012C6D8.Get(0x82)->Unk7F1C27E4(0x82, s_aAZombieScheduleRubEyesTasks, 2, lbl_801981A4, 2, "ZombieSchedule_RubEyes");
    g_oUnk8012C6D8.Get(0x83)->Unk7F1C27E4(0x83, s_aAZombieScheduleScratchHeadTasks, 2, lbl_801981A4, 2, "ZombieSchedule_ScratchHead");
    g_oUnk8012C6D8.Get(0x84)->Unk7F1C27E4(0x84, s_aAZombieScheduleCowerTasks, 3, lbl_801981A4, 2, "ZombieSchedule_Cower");
    g_oUnk8012C6D8.Get(0x85)->Unk7F1C27E4(0x85, s_aAZombieScheduleSummonTasks, 5, lbl_801981A4, 2, "ZombieSchedule_Summon");
    g_oUnk8012C6D8.Get(0x86)->Unk7F1C27E4(0x86, s_aAZombieScheduleStunnedTasks, 3, &lbl_801981AC, 1, "ZombieSchedule_Stunned");
}

void AZombieSchedule::DeinitialiseClass() {}

TBOOL AZombieSchedule::StartTask(TINT a_iUnk)
{
    m_pUnk18->m_fUnkC = 0.0f;
    switch (a_iUnk) {
    case 0x95:
    case 0x96:
    case 0x97: {
        return m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, a_iUnk);
    }
    case 0x26: {
        ((AZombieBase *)Unk7F1A76E4())->SetStunned(1);
        return m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0x26);
    }
    case 0x21: {
        if (GetBehaviour()->GetSelectedEnemy() != TNULL) {
            ANTWorldEntity *pTarget = (ANTWorldEntity *)GetBehaviour()->GetSelectedEnemy();
            TVector4 v = pTarget->m_vTranslation - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
            v.NormaliseXZ();
            ((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->SetFacing(v);
        }
        return TTRUE;
    }
    case 0x98: {
        if (((AZombieBase *)Unk7F1A76E4())->IsSummonSpaceFree())
            return m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0x98);
        return 0;
    }
    case 0xF: {
        TFLOAT fMin = 2.0f;
        TFLOAT fMax = 5.0f;
        m_fUnk40 = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        return m_pUnk20->HandleTaskStart(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, a_iUnk);
    }
    case 0: {
        // DEADLOCAL: the original's goal is at 0x18 in the frame and nothing
        // touches the 16 bytes at 0x8 here; the type and name are guesses.
        TVector4 vUnused;
        TVector4 vGoal = m_pUnk20->GetWanderPosition(3.5f);
        return !((AAINavigator *)m_pUnk24)->BuildPath(vGoal, 0, 0.01f, 0);
    }
    case 4: {
        if (m_pUnk18->GetSchedule() == 0x80) {
            ((ANTWorldEntity *)m_pUnk0C)->SetState(1, -1.0f);
            return TTRUE;
        }
        return m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), 4);
    }
    default:
        return AAISchedule::StartTask(a_iUnk);
    }
}

void AZombieSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0xF:
        if (m_fUnk40 < m_pUnk18->m_fUnkC)
            Unk7F1A7EB0(0xF);
        return;
    case 9:
    case 0x95:
    case 0x96:
    case 0x97:
    case 0x98: {
        TFLOAT fTask = m_pUnk18->Unk7F0E8424();
        TFLOAT fZero = 0.0f;
        if (fTask > fZero) {
            TFLOAT fTime = m_pUnk18->m_fUnkC;
            if (fTime > m_pUnk18->Unk7F0E8424())
                Unk7F1A7EB0(a_iUnk);
        }
        return;
    }
    case 0x21:
        Unk7F1A7EB0(0x21);
        return;
    case 0x26:
        if (((AZombieBase *)Unk7F1A76E4())->m_iUnk328 == 0
            && ((ANTWorldEntity *)m_pUnk0C)->GetState() != 3)
            Unk7F1A7EB0(0x26);
        return;
    default:
        AAISchedule::UpdateTask(a_iUnk, a_fDeltaTime);
    }
}

void AZombieSchedule::OnTaskFailed(TINT a_iUnk)
{
    if (a_iUnk == 0x26)
        ((AZombieBase *)Unk7F1A76E4())->SetStunned(0);
    AAISchedule::OnTaskFailed(a_iUnk);
}

void AZombieSchedule::Unk7F1A7EB0(TINT a_iUnk)
{
    if (a_iUnk == 0x26)
        ((AZombieBase *)Unk7F1A76E4())->SetStunned(0);
    AAISchedule::OnTaskFinished(a_iUnk, 0);
}

void *AZombieSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk8012C6D8.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk8012C6D8.m_iUnk0 + 8);
    if (bInRange)
        return g_oUnk8012C6D8.Get(a_iUnk);
    return AAISchedule::GetScheduleData(a_iUnk);
}

TFLOAT AZombieSchedule::StrippedNegOne() { return -1.0f; }

TClass AZombieSchedule::ms_oClass("AZombieSchedule", &AAISchedule::ms_oClass,
                                  AZombieSchedule::CreateTObject,
                                  AZombieSchedule::CreateTObjectInPlace,
                                  AZombieSchedule::InitialiseClass,
                                  AZombieSchedule::DeinitialiseClass,
                                  0x10000, sizeof(AZombieSchedule), 4);

TUnk7F1C27E4Table<8> g_oUnk8012C6D8;
