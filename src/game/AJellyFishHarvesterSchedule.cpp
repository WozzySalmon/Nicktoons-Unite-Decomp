// Unit 0x7F0E81A0-0x7F0E86AC (was game/AJellyFishHarvesterSchedule.cpp):
// AJellyFishHarvesterSchedule (include/game/AJellyFishHarvesterSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or
// a header that does.
#include "toshi/TRenderName.h"
#include "game/AJellyFishHarvesterSchedule.h"

// Task lists built by other units.
extern const AAITask g_aHarvesterFaceTasks[] __asm__("g_aHarvesterFaceTasks");
extern const AAITask g_aHarvesterChaseTasks[] __asm__("g_aHarvesterChaseTasks");
extern const AAITask g_aHarvesterSpitOutTasks[] __asm__("g_aHarvesterSpitOutTasks");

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
    g_oJellyFishHarvesterSchedules.m_iFirstId = 0x41;
    g_oJellyFishHarvesterSchedules.Get(0x41)->SetSchedule(0x41, g_aHarvesterFaceTasks, 1, pList, 12, "JFHarvesterSchedule_Face");
    g_oJellyFishHarvesterSchedules.Get(0x42)->SetSchedule(0x42, g_aHarvesterChaseTasks, 1, pList, 12, "JFHarvesterSchedule_Chase");
    g_oJellyFishHarvesterSchedules.Get(0x43)->SetSchedule(0x43, g_aHarvesterSpitOutTasks, 1, TNULL, 0, "JFHarvesterSchedule_SpitOut");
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
        ((ANTWorldEntity *)m_pOwner)->SetState(0x46, -1.0f);
        return TTRUE;
    case 0x62:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x47, -1.0f);
        return TTRUE;
    case 0x63:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x48, -1.0f);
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
        TFLOAT fValue = m_pManager->GetTaskTimeLimit();
        if (fValue > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit())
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
    if (a_iUnk >= g_oJellyFishHarvesterSchedules.m_iFirstId)
        bInRange = (a_iUnk < g_oJellyFishHarvesterSchedules.m_iFirstId + 3);
    if (bInRange)
        return g_oJellyFishHarvesterSchedules.Get(a_iUnk);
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

AAIScheduleTable<3> g_oJellyFishHarvesterSchedules;
