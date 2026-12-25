// Unit 0x7F0AF118-0x7F0AF4F0 (was game/ADoodleBobSchedule.cpp):
// ADoodleBobSchedule (include/game/ADoodleBobSchedule.h).

#include <new>
#include "game/ADoodleBobSchedule.h"

extern const TINT g_iDoodleBobInterrupt = 0x7D;

// Data of this unit at 0x8005AC30: three (id, float) pairs. External
// linkage keeps the array before the unit's strings and vtable.
extern const AAITask s_aUnk[] = {
    { 7, 0.0f },
    { 0x94, 1.0f },
    { 4, 0.0f },
};

TClass *ADoodleBobSchedule::GetClass() const { return &ms_oClass; }
TObject *ADoodleBobSchedule::CreateTObject() { return new ADoodleBobSchedule(); }
TObject *ADoodleBobSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADoodleBobSchedule(); }

void ADoodleBobSchedule::InitialiseClass()
{
    s_oDoodleBobSchedules.m_iUnk0 = 0x7d;
    s_oDoodleBobSchedules.m_oRecord.SetSchedule(0x7d, s_aUnk, 3, 0, 0, "DoodleBob_AvoidAttack");
}

void ADoodleBobSchedule::DeinitialiseClass() {}

ADoodleBobSchedule::ADoodleBobSchedule()
{
    AppendCustomInterruptToSchedule(1, &g_iDoodleBobInterrupt, 1);
}

ADoodleBobSchedule::~ADoodleBobSchedule() {}

TBOOL ADoodleBobSchedule::StartTask(TINT a_iTask)
{
    if (a_iTask == 0x94) {
        return m_pBehaviour->HandleTaskStart(m_pManager->m_ppTasks ? m_pManager->m_iSchedule : -1, 0x94);
    } else {
        return AAISchedule::StartTask(a_iTask);
    }
}

void ADoodleBobSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    if (a_iTask == 0x94) {
        TFLOAT f = m_pManager->GetTaskTimeLimit();

        if (f > 0.0f) {
            TFLOAT fTime = m_pManager->GetTaskTime();
            TFLOAT fLimit = m_pManager->GetTaskTimeLimit();

            if (fTime > fLimit)
                OnTaskFinished(a_iTask, 0);
        }
    } else {
        AAISchedule::UpdateTask(a_iTask, a_fDeltaTime);
    }
}

void *ADoodleBobSchedule::GetScheduleData(TINT a_iSchedule)
{
    TINT iBase = s_oDoodleBobSchedules.m_iUnk0;
    TINT iId = a_iSchedule;
    TINT iFound = 0;

    if (iId >= iBase) {
        if (iId < iBase + 1)
            iFound = 1;
    }

    if (iFound) {
        return &s_oDoodleBobSchedules.m_oRecord + (iId - iBase);
    } else {
        return AAISchedule::GetScheduleData(a_iSchedule);
    }
}

TClass ADoodleBobSchedule::ms_oClass("ADoodleBobSchedule", &AAISchedule::ms_oClass, ADoodleBobSchedule::CreateTObject, ADoodleBobSchedule::CreateTObjectInPlace,
                       ADoodleBobSchedule::InitialiseClass, ADoodleBobSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ADoodleBobSchedule), 4);

ADoodleBobScheduleTable s_oDoodleBobSchedules;
