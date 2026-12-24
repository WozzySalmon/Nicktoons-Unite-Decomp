// Unit 0x7F0E81A0-0x7F0E86AC (was game/Unk7F0E81A0.cpp):
// AJellyFishHarvesterSchedule (include/game/AJellyFishHarvesterSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or
// a header that does.
#include "toshi/TRenderName.h"
#include "game/AJellyFishHarvesterSchedule.h"

// Task lists built by other units.
extern const TUnk7F1C2378Pair lbl_80197E28[] __asm__("lbl_80197E28");
extern const TUnk7F1C2378Pair lbl_80197E30[] __asm__("lbl_80197E30");
extern const TUnk7F1C2378Pair lbl_80197E38[] __asm__("lbl_80197E38");

// The int table after the vtable and the class name.
static const TINT s_aiUnkTasksJF[12] = {
    0x41, 0x42, 0x43, 4, 0x16, 0x17, 0x10, 9, 10, 11, 0x13, 0x14,
};

TClass *AJellyFishHarvesterSchedule::GetClass() const { return &ms_oClass; }
TObject *AJellyFishHarvesterSchedule::CreateTObject() { return new AJellyFishHarvesterSchedule(); }
TObject *AJellyFishHarvesterSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishHarvesterSchedule(); }

void AJellyFishHarvesterSchedule::InitialiseClass()
{
    const void *pList = s_aiUnkTasksJF;
    g_oUnk80128CDC.m_iUnk0 = 0x41;
    g_oUnk80128CDC.Get(0x41)->SetSchedule(0x41, lbl_80197E28, 1, pList, 12, "JFHarvesterSchedule_Face");
    g_oUnk80128CDC.Get(0x42)->SetSchedule(0x42, lbl_80197E30, 1, pList, 12, "JFHarvesterSchedule_Chase");
    g_oUnk80128CDC.Get(0x43)->SetSchedule(0x43, lbl_80197E38, 1, TNULL, 0, "JFHarvesterSchedule_SpitOut");
}

void AJellyFishHarvesterSchedule::DeinitialiseClass() {}

AJellyFishHarvesterSchedule::AJellyFishHarvesterSchedule()
{
    AppendCustomInterruptToSchedule(0, s_aiUnkTasksJF, 12);
    AppendCustomInterruptToSchedule(1, s_aiUnkTasksJF, 12);
}

void AJellyFishHarvesterSchedule::OnTaskFailed(TINT a_iUnk)
{
    AEnemySchedule::OnTaskFailed(a_iUnk);
}

void AJellyFishHarvesterSchedule::FinishTask(TINT a_iUnk)
{
    AEnemySchedule::OnTaskFinished(a_iUnk, TFALSE);
}

TBOOL AJellyFishHarvesterSchedule::StartTask(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x61:
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0x46, -1.0f);
        return TTRUE;
    case 0x62:
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0x47, -1.0f);
        return TTRUE;
    case 0x63:
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0x48, -1.0f);
        return TTRUE;
    default:
        return AEnemySchedule::StartTask(a_iUnk);
    }
}

void AJellyFishHarvesterSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0x61:
        UpdateMoveTask(a_fDeltaTime);
        // fall through
    case 0x62:
    case 0x63: {
        TFLOAT fValue = m_pUnk18->GetTaskTimeLimit();
        if (fValue > 0.0f && m_pUnk18->GetTaskTime() > m_pUnk18->GetTaskTimeLimit())
            FinishTask(a_iUnk);
        return;
    }
    default:
        AEnemySchedule::UpdateTask(a_iUnk, a_fDeltaTime);
    }
}

void *AJellyFishHarvesterSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = TFALSE;
    if (a_iUnk >= g_oUnk80128CDC.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk80128CDC.m_iUnk0 + 3);
    if (bInRange)
        return g_oUnk80128CDC.Get(a_iUnk);
    return AEnemySchedule::GetScheduleData(a_iUnk);
}

TFLOAT AJellyFishHarvesterSchedule::StrippedConstant()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}

TClass AJellyFishHarvesterSchedule::ms_oClass("AJellyFishHarvesterSchedule", &AEnemySchedule::ms_oClass,
                                              AJellyFishHarvesterSchedule::CreateTObject,
                                              AJellyFishHarvesterSchedule::CreateTObjectInPlace,
                                              AJellyFishHarvesterSchedule::InitialiseClass,
                                              AJellyFishHarvesterSchedule::DeinitialiseClass,
                                              0x10000, sizeof(AJellyFishHarvesterSchedule), 4);

TUnk7F1C27E4Table<3> g_oUnk80128CDC;
