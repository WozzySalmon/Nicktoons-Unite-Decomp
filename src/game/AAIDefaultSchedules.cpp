// Unit 0x7F1C2378-0x7F1C27E4: AAIDefaultSchedules, a TObject whose
// InitialiseClass builds the table of default AI schedules at 0x8012CD70.

#include <new>
#include "game/AAIDefaultSchedules.h"

// Each schedule's task list, in the original's .rodata order.
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesPatrolTasks[3] = {{1, 0.0f}, {4, 0.0f}, {15, 2.3f}};
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesRecoilTasks[2] = {{7, 0.0f}, {9, 1.0f}};
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesKnockbackTasks[2] = {{7, 0.0f}, {10, 1.0f}};
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesKnockdownTasks[2] = {{7, 0.0f}, {11, 1.0f}};
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesDeathTasks[2] = {{7, 0.0f}, {16, 2.0f}};
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesFreezeTasks[2] = {{7, 0.0f}, {15, 5.0f}};
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesSmashedNormalTasks[2] = {{7, 0.0f}, {12, 0.5f}};
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesSmashedShortTasks[2] = {{7, 0.0f}, {13, 0.5f}};
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesSmashedLongTasks[2] = {{7, 0.0f}, {14, 0.5f}};

// The allowed interrupts. File-local, so the compiler writes them at the end
// of the unit, after the class name, as in the original.
static const TINT s_aiAAIDefaultSchedulesInterrupts[11] = {4, 2, 3, 5, 6, 9, 10, 11, 8, 7, 0x73};
static const TINT s_aiAAIDefaultSchedulesPatrolInterrupts[7] = {4, 5, 6, 9, 10, 11, 2};
static const TINT s_aiAAIDefaultSchedulesHitInterrupts[4] = {7, 0x10, 0x38, 0x5E};

// The one-task lists and the freeze interrupts in .sdata2, defined after
// InitialiseClass. The task lists are declared without a size
// (InitialiseClass reaches them with lis/addi), the interrupt list with its
// size (reached through r13).
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesIdleTasks[];
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesFollowPlayerTasks[];
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesMoveToGoalTasks[];
extern const TINT s_aiAAIDefaultSchedulesFreezeInterrupts[2];

TClass *AAIDefaultSchedules::GetClass() const { return &ms_oClass; }

TObject *AAIDefaultSchedules::CreateTObject() { return new AAIDefaultSchedules(); }

TObject *AAIDefaultSchedules::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) AAIDefaultSchedules();
}

void AAIDefaultSchedules::InitialiseClass()
{
    lbl_8012CD70.m_iUnk0 = 0;
    lbl_8012CD70.Get(0)->Unk7F1C27E4(0, s_aAAIDefaultSchedulesPatrolTasks, 3, s_aiAAIDefaultSchedulesPatrolInterrupts, 7, "Default_Patrol");
    const TINT *pList = s_aiAAIDefaultSchedulesInterrupts;
    lbl_8012CD70.Get(1)->Unk7F1C27E4(1, s_aAAIDefaultSchedulesIdleTasks, 1, pList, 0xB, "Default_Idle");
    lbl_8012CD70.Get(2)->Unk7F1C27E4(2, s_aAAIDefaultSchedulesFollowPlayerTasks, 1, pList, 0xB, "Default_FollowPlayer");
    lbl_8012CD70.Get(3)->Unk7F1C27E4(3, s_aAAIDefaultSchedulesMoveToGoalTasks, 1, pList, 0xB, "Default_MoveToGoal");
    const TINT *pHit = s_aiAAIDefaultSchedulesHitInterrupts;
    lbl_8012CD70.Get(4)->Unk7F1C27E4(4, s_aAAIDefaultSchedulesRecoilTasks, 2, pHit, 4, "Default_recoil");
    lbl_8012CD70.Get(5)->Unk7F1C27E4(5, s_aAAIDefaultSchedulesKnockbackTasks, 2, pHit, 4, "Default_knockback");
    lbl_8012CD70.Get(6)->Unk7F1C27E4(6, s_aAAIDefaultSchedulesKnockdownTasks, 2, pHit, 4, "Default_knockdown");
    lbl_8012CD70.Get(7)->Unk7F1C27E4(7, s_aAAIDefaultSchedulesDeathTasks, 2, TNULL, 0, "Default_Death");
    lbl_8012CD70.Get(8)->Unk7F1C27E4(8, s_aAAIDefaultSchedulesFreezeTasks, 2, s_aiAAIDefaultSchedulesFreezeInterrupts, 2, "Default_freeze");
    lbl_8012CD70.Get(9)->Unk7F1C27E4(9, s_aAAIDefaultSchedulesSmashedNormalTasks, 2, pHit, 4, "Default_SmashedNormal");
    lbl_8012CD70.Get(10)->Unk7F1C27E4(10, s_aAAIDefaultSchedulesSmashedShortTasks, 2, pHit, 4, "Default_SmashedShort");
    lbl_8012CD70.Get(11)->Unk7F1C27E4(11, s_aAAIDefaultSchedulesSmashedLongTasks, 2, pHit, 4, "Default_SmashedLong");
}

extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesIdleTasks[1] = {{0xF, 0.3f}};
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesFollowPlayerTasks[1] = {{6, 2.5f}};
extern const TUnk7F1C2378Pair s_aAAIDefaultSchedulesMoveToGoalTasks[1] = {{4, 0.0f}};
extern const TINT s_aiAAIDefaultSchedulesFreezeInterrupts[2] = {4, 7};

void AAIDefaultSchedules::DeinitialiseClass() {}

TClass AAIDefaultSchedules::ms_oClass("AAIDefaultSchedules", &TObject::ms_oClass,
                                      AAIDefaultSchedules::CreateTObject,
                                      AAIDefaultSchedules::CreateTObjectInPlace,
                                      AAIDefaultSchedules::InitialiseClass,
                                      AAIDefaultSchedules::DeinitialiseClass,
                                      0x10000, sizeof(AAIDefaultSchedules), 4);

TUnk7F1C27E4Table<12> lbl_8012CD70 __asm__("lbl_8012CD70");
