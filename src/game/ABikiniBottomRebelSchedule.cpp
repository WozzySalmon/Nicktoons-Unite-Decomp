// Unit 0x7F0AE18C-0x7F0AE578 (to become game/ABikiniBottomRebelSchedule.cpp):
// ABikiniBottomRebelSchedule (include/game/ABikiniBottomRebelSchedule.h).

#include <new>
#include "game/ABikiniBottomRebelSchedule.h"
#include "game/AAIBehaviour.h"

// The value 0x7B, shared by the two custom interrupts this schedule adds.
extern const TINT lbl_80197D44 __asm__("lbl_80197D44");

// The two tasks of "BikiniBottomRebel_Salute" (id 0x7B): id 7 waits 0
// seconds, then id 0x93 waits 2 seconds.
extern const TUnk7F1C2378PairAligned s_aSaluteTasks[2] = {
    {{7, 0.0f}}, {{0x93, 2.0f}},
};

// Defined after the TClass so its constructor runs after the class's one.
extern TUnk7F1C27E4Table<1> g_oUnk80127818;

TClass *ABikiniBottomRebelSchedule::GetClass() const { return &ms_oClass; }
TObject *ABikiniBottomRebelSchedule::CreateTObject() { return new ABikiniBottomRebelSchedule(); }
TObject *ABikiniBottomRebelSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ABikiniBottomRebelSchedule(); }

void ABikiniBottomRebelSchedule::InitialiseClass()
{
    g_oUnk80127818.m_iUnk0 = 0x7B;
    g_oUnk80127818.Get(0x7B)->Unk7F1C27E4(0x7B, s_aSaluteTasks, 2, TNULL, 0, "BikiniBottomRebel_Salute");
}

void ABikiniBottomRebelSchedule::DeinitialiseClass() {}

ABikiniBottomRebelSchedule::ABikiniBottomRebelSchedule()
{
    AppendCustomInterruptToSchedule(0, &lbl_80197D44, 1);
    AppendCustomInterruptToSchedule(1, &lbl_80197D44, 1);
}

ABikiniBottomRebelSchedule::~ABikiniBottomRebelSchedule() {}

TBOOL ABikiniBottomRebelSchedule::StartTask(TINT a_iUnk)
{
    if (a_iUnk == 0x93) {
        AAIScheduleManager *pManager = m_pUnk18;
        return m_pUnk20->HandleTaskStart(pManager->m_pUnk4 != TNULL ? pManager->m_iUnk8 : -1, 0x93);
    }
    return AAISchedule::StartTask(a_iUnk);
}

void ABikiniBottomRebelSchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    if (a_iUnk == 0x93) {
        TFLOAT fUnk = (m_pUnk18->m_pUnk4 != TNULL) ? (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : 0.0f;
        TFLOAT fZero = 0.0f;
        if (fUnk <= fZero)
            return;
        TFLOAT fTime = m_pUnk18->m_fUnkC;
        TFLOAT fLimit = (m_pUnk18->m_pUnk4 != TNULL) ? (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : fZero;
        if (fTime <= fLimit)
            return;
        OnTaskFinished(a_iUnk, 0);
        return;
    }
    AAISchedule::UpdateTask(a_iUnk, a_fDeltaTime);
}

void *ABikiniBottomRebelSchedule::GetScheduleData(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk80127818.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk80127818.m_iUnk0 + 1);
    if (bInRange)
        return g_oUnk80127818.Get(a_iUnk);
    return AAISchedule::GetScheduleData(a_iUnk);
}

TClass ABikiniBottomRebelSchedule::ms_oClass("ABikiniBottomRebelSchedule", &AAISchedule::ms_oClass,
                                             ABikiniBottomRebelSchedule::CreateTObject,
                                             ABikiniBottomRebelSchedule::CreateTObjectInPlace,
                                             ABikiniBottomRebelSchedule::InitialiseClass,
                                             ABikiniBottomRebelSchedule::DeinitialiseClass,
                                             0x10000, sizeof(ABikiniBottomRebelSchedule), 4);

// The schedule definition table at lbl_80127818 (one record, id 0x7B).
TUnk7F1C27E4Table<1> g_oUnk80127818;
