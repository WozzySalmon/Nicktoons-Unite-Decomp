// Unit 0x7F1C2378-0x7F1C27E4: AAIDefaultSchedules, a TObject whose
// InitialiseClass builds the table of default AI schedules at 0x8012CD70.

#include <new>
#include "game/AAIDefaultSchedules.h"

// Nineteen { int, float } pairs. The later calls point at the int of
// eight of those pairs.
static const TUnk7F1C2378Pair lbl_8009813C[19] __asm__("lbl_8009813C") = {
    {1, 0.0f}, {4, 0.0f}, {15, 2.3f}, {7, 0.0f}, {9, 1.0f}, {7, 0.0f},
    {10, 1.0f}, {7, 0.0f}, {11, 1.0f}, {7, 0.0f}, {16, 2.0f}, {7, 0.0f},
    {15, 5.0f}, {7, 0.0f}, {12, 0.5f}, {7, 0.0f}, {13, 0.5f}, {7, 0.0f},
    {14, 0.5f},
};

static const TINT lbl_800982FC[11] __asm__("lbl_800982FC") = {4, 2, 3, 5, 6, 9, 10, 11, 8, 7, 0x73};
static const TINT lbl_80098328[7] __asm__("lbl_80098328") = {4, 5, 6, 9, 10, 11, 2};
static const TINT lbl_80098344[4] __asm__("lbl_80098344") = {7, 0x10, 0x38, 0x5E};

static const TUnk7F1C2378Pair lbl_801981DC[1] __asm__("lbl_801981DC") = {{0x0F, 0.3f}};
static const TUnk7F1C2378Pair lbl_801981E4[1] __asm__("lbl_801981E4") = {{6, 2.5f}};
static const TUnk7F1C2378Pair lbl_801981EC[1] __asm__("lbl_801981EC") = {{4, 0.0f}};
static const TUnk7F1C2378SData lbl_801981F4 __asm__("lbl_801981F4") = {{4, 7, 99}, 0.7f, 0.5f};

TClass *AAIDefaultSchedules::GetClass() const { return &ms_oClass; }

TObject *AAIDefaultSchedules::CreateTObject() { return new AAIDefaultSchedules(); }

TObject *AAIDefaultSchedules::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) AAIDefaultSchedules();
}

void AAIDefaultSchedules::InitialiseClass()
{
    lbl_8012CD70.m_iUnk0 = 0;
    const void *pList;
    lbl_8012CD70.Get(0)->Unk7F1C27E4(0, lbl_8009813C, 3, lbl_80098328, 7, "Default_Patrol");
    pList = lbl_800982FC;
    lbl_8012CD70.Get(1)->Unk7F1C27E4(1, lbl_801981DC, 1, pList, 0xB, "Default_Idle");
    lbl_8012CD70.Get(2)->Unk7F1C27E4(2, lbl_801981E4, 2, pList, 0xB, "Default_FollowPlayer");
    lbl_8012CD70.Get(3)->Unk7F1C27E4(3, lbl_801981EC, 3, pList, 0xB, "Default_MoveToGoal");
    pList = lbl_80098344;
    lbl_8012CD70.Get(4)->Unk7F1C27E4(4, &lbl_8009813C[3].m_iUnk0, 2, pList, 4, "Default_recoil");
    lbl_8012CD70.Get(5)->Unk7F1C27E4(5, &lbl_8009813C[5].m_iUnk0, 2, pList, 4, "Default_knockback");
    lbl_8012CD70.Get(6)->Unk7F1C27E4(6, &lbl_8009813C[7].m_iUnk0, 2, pList, 4, "Default_knockdown");
    pList = TNULL;
    lbl_8012CD70.Get(7)->Unk7F1C27E4(7, &lbl_8009813C[9].m_iUnk0, 2, pList, 0, "Default_Death");
    pList = &lbl_801981F4;
    lbl_8012CD70.Get(8)->Unk7F1C27E4(8, &lbl_8009813C[11].m_iUnk0, 2, pList, 2, "Default_freeze");
    pList = lbl_80098344;
    pList = lbl_80098344;
    lbl_8012CD70.Get(9)->Unk7F1C27E4(9, &lbl_8009813C[13].m_iUnk0, 2, pList, 4, "Default_SmashedNormal");
    pList = lbl_80098344;
    lbl_8012CD70.Get(10)->Unk7F1C27E4(10, &lbl_8009813C[15].m_iUnk0, 2, pList, 4, "Default_SmashedShort");
    lbl_8012CD70.Get(11)->Unk7F1C27E4(11, &lbl_8009813C[17].m_iUnk0, 2, pList, 4, "Default_SmashedLong");
}

void AAIDefaultSchedules::DeinitialiseClass() {}

TClass AAIDefaultSchedules::ms_oClass("AAIDefaultSchedules", &TObject::ms_oClass,
                                      AAIDefaultSchedules::CreateTObject,
                                      AAIDefaultSchedules::CreateTObjectInPlace,
                                      AAIDefaultSchedules::InitialiseClass,
                                      AAIDefaultSchedules::DeinitialiseClass,
                                      0x10000, sizeof(AAIDefaultSchedules), 4);

TUnk7F1C27E4Table<12> lbl_8012CD70 __asm__("lbl_8012CD70");
