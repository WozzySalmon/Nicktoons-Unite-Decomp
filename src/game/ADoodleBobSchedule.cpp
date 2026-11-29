// Unit 0x7F0AF118-0x7F0AF4F0 (was game/Unk7F0AF118.cpp):
// ADoodleBobSchedule (include/game/ADoodleBobSchedule.h).

#include <new>
#include "game/ADoodleBobSchedule.h"

extern const TINT lbl_80197D48 __asm__("lbl_80197D48");

// Data of this unit at 0x8005AC30: three (id, float) pairs. External
// linkage keeps the array before the unit's strings and vtable.
extern const TUnk7F1C2378Pair s_aUnk[] = {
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
    s_oDoodleBobSchedules.m_oRecord.Unk7F1C27E4(0x7d, s_aUnk, 3, 0, 0, "DoodleBob_AvoidAttack");
}

void ADoodleBobSchedule::DeinitialiseClass() {}

ADoodleBobSchedule::ADoodleBobSchedule()
{
    Unk7F1C17FC(1, &lbl_80197D48, 1);
}

ADoodleBobSchedule::~ADoodleBobSchedule() {}

TBOOL ADoodleBobSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    if (a_iUnk == 0x94) {
        return m_pUnk20->Unk7F1B9C20(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, 0x94);
    } else {
        return AAISchedule::Unk7F1C0EC0(a_iUnk);
    }
}

void ADoodleBobSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    if (a_iUnk == 0x94) {
        TFLOAT f = m_pUnk18->Unk7F0E8424();

        if (!(f <= 0.0f)) {
            TFLOAT fTime = m_pUnk18->Unk7F0E8438();
            TFLOAT fLimit = m_pUnk18->Unk7F0E8424();

            if (!(fTime <= fLimit))
                Unk7F1C0C58(a_iUnk, 0);
        }
    } else {
        AAISchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
    }
}

void *ADoodleBobSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TINT iBase = s_oDoodleBobSchedules.m_iUnk0;
    TINT iId = a_iUnk;
    TINT iFound = 0;

    if (iId >= iBase) {
        if (iId < iBase + 1)
            iFound = 1;
    }

    if (iFound) {
        return &s_oDoodleBobSchedules.m_oRecord + (iId - iBase);
    } else {
        return AAISchedule::Unk7F1C1D6C(a_iUnk);
    }
}

TClass ADoodleBobSchedule::ms_oClass("ADoodleBobSchedule", &AAISchedule::ms_oClass, ADoodleBobSchedule::CreateTObject, ADoodleBobSchedule::CreateTObjectInPlace,
                       ADoodleBobSchedule::InitialiseClass, ADoodleBobSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ADoodleBobSchedule), 4);

TUnk801278F0 s_oDoodleBobSchedules;
