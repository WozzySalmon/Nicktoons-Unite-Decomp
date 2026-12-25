// Unit 0x7F1C2378-0x7F1C27E4: AAIDefaultSchedules, a TObject whose
// InitialiseClass builds the table of default AI schedules at 0x8012CD70.

#include <new>
#include "game/AAIDefaultSchedules.h"

// Each schedule's task list, in the original's .rodata order.
extern const AAITask s_aAAIDefaultSchedulesPatrolTasks[3] = {{1, 0.0f}, {4, 0.0f}, {15, 2.3f}};
extern const AAITask s_aAAIDefaultSchedulesRecoilTasks[2] = {{7, 0.0f}, {9, 1.0f}};
extern const AAITask s_aAAIDefaultSchedulesKnockbackTasks[2] = {{7, 0.0f}, {10, 1.0f}};
extern const AAITask s_aAAIDefaultSchedulesKnockdownTasks[2] = {{7, 0.0f}, {11, 1.0f}};
extern const AAITask s_aAAIDefaultSchedulesDeathTasks[2] = {{7, 0.0f}, {16, 2.0f}};
extern const AAITask s_aAAIDefaultSchedulesFreezeTasks[2] = {{7, 0.0f}, {15, 5.0f}};
extern const AAITask s_aAAIDefaultSchedulesSmashedNormalTasks[2] = {{7, 0.0f}, {12, 0.5f}};
extern const AAITask s_aAAIDefaultSchedulesSmashedShortTasks[2] = {{7, 0.0f}, {13, 0.5f}};
extern const AAITask s_aAAIDefaultSchedulesSmashedLongTasks[2] = {{7, 0.0f}, {14, 0.5f}};

// The allowed interrupts. File-local, so the compiler writes them at the end
// of the unit, after the class name, as in the original.
static const TINT s_aiAAIDefaultSchedulesInterrupts[11] = {4, 2, 3, 5, 6, 9, 10, 11, 8, 7, 0x73};
static const TINT s_aiAAIDefaultSchedulesPatrolInterrupts[7] = {4, 5, 6, 9, 10, 11, 2};
static const TINT s_aiAAIDefaultSchedulesHitInterrupts[4] = {7, 0x10, 0x38, 0x5E};

// The one-task lists and the freeze interrupts in .sdata2, defined after
// InitialiseClass. The task lists are declared without a size
// (InitialiseClass reaches them with lis/addi), the interrupt list with its
// size (reached through r13).
extern const AAITask s_aAAIDefaultSchedulesIdleTasks[];
extern const AAITask s_aAAIDefaultSchedulesFollowPlayerTasks[];
extern const AAITask s_aAAIDefaultSchedulesMoveToGoalTasks[];
extern const TINT s_aiAAIDefaultSchedulesFreezeInterrupts[2];

TClass *AAIDefaultSchedules::GetClass() const { return &ms_oClass; }

TObject *AAIDefaultSchedules::CreateTObject() { return new AAIDefaultSchedules(); }

TObject *AAIDefaultSchedules::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) AAIDefaultSchedules();
}

void AAIDefaultSchedules::InitialiseClass()
{
    g_oDefaultSchedules.m_iFirstId = 0;
    g_oDefaultSchedules.Get(0)->SetSchedule(0, s_aAAIDefaultSchedulesPatrolTasks, 3, s_aiAAIDefaultSchedulesPatrolInterrupts, 7, "Default_Patrol");
    const TINT *pList = s_aiAAIDefaultSchedulesInterrupts;
    g_oDefaultSchedules.Get(1)->SetSchedule(1, s_aAAIDefaultSchedulesIdleTasks, 1, pList, 0xB, "Default_Idle");
    g_oDefaultSchedules.Get(2)->SetSchedule(2, s_aAAIDefaultSchedulesFollowPlayerTasks, 1, pList, 0xB, "Default_FollowPlayer");
    g_oDefaultSchedules.Get(3)->SetSchedule(3, s_aAAIDefaultSchedulesMoveToGoalTasks, 1, pList, 0xB, "Default_MoveToGoal");
    const TINT *pHit = s_aiAAIDefaultSchedulesHitInterrupts;
    g_oDefaultSchedules.Get(4)->SetSchedule(4, s_aAAIDefaultSchedulesRecoilTasks, 2, pHit, 4, "Default_recoil");
    g_oDefaultSchedules.Get(5)->SetSchedule(5, s_aAAIDefaultSchedulesKnockbackTasks, 2, pHit, 4, "Default_knockback");
    g_oDefaultSchedules.Get(6)->SetSchedule(6, s_aAAIDefaultSchedulesKnockdownTasks, 2, pHit, 4, "Default_knockdown");
    g_oDefaultSchedules.Get(7)->SetSchedule(7, s_aAAIDefaultSchedulesDeathTasks, 2, TNULL, 0, "Default_Death");
    g_oDefaultSchedules.Get(8)->SetSchedule(8, s_aAAIDefaultSchedulesFreezeTasks, 2, s_aiAAIDefaultSchedulesFreezeInterrupts, 2, "Default_freeze");
    g_oDefaultSchedules.Get(9)->SetSchedule(9, s_aAAIDefaultSchedulesSmashedNormalTasks, 2, pHit, 4, "Default_SmashedNormal");
    g_oDefaultSchedules.Get(10)->SetSchedule(10, s_aAAIDefaultSchedulesSmashedShortTasks, 2, pHit, 4, "Default_SmashedShort");
    g_oDefaultSchedules.Get(11)->SetSchedule(11, s_aAAIDefaultSchedulesSmashedLongTasks, 2, pHit, 4, "Default_SmashedLong");
}

extern const AAITask s_aAAIDefaultSchedulesIdleTasks[1] = {{0xF, 0.3f}};
extern const AAITask s_aAAIDefaultSchedulesFollowPlayerTasks[1] = {{6, 2.5f}};
extern const AAITask s_aAAIDefaultSchedulesMoveToGoalTasks[1] = {{4, 0.0f}};
extern const TINT s_aiAAIDefaultSchedulesFreezeInterrupts[2] = {4, 7};

void AAIDefaultSchedules::DeinitialiseClass() {}

TClass AAIDefaultSchedules::ms_oClass("AAIDefaultSchedules", &TObject::ms_oClass,
                                      AAIDefaultSchedules::CreateTObject,
                                      AAIDefaultSchedules::CreateTObjectInPlace,
                                      AAIDefaultSchedules::InitialiseClass,
                                      AAIDefaultSchedules::DeinitialiseClass,
                                      0x10000, sizeof(AAIDefaultSchedules), 4);

AAIScheduleTable<12> g_oDefaultSchedules __asm__("g_oDefaultSchedules");
