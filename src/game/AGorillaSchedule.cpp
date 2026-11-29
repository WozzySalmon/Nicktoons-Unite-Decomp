// Unit 0x7F1A9868-0x7F1A9D0C: AGorillaSchedule
// (include/game/AGorillaSchedule.h).

#include <new>
#include "game/AGorillaSchedule.h"
#include "game/AAIBehaviour.h"

// A constant built by another unit: the default recoil tasks.
extern const TINT lbl_801981B0 __asm__("lbl_801981B0");

TClass *AGorillaSchedule::GetClass() const { return &ms_oClass; }
TObject *AGorillaSchedule::CreateTObject() { return new AGorillaSchedule(); }
TObject *AGorillaSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGorillaSchedule(); }

AGorillaSchedule::AGorillaSchedule()
{
    Unk7F1C17FC(1, &lbl_801981B0, 1);
    Unk7F1C17FC(0, &lbl_801981B0, 1);
}

void AGorillaSchedule::InitialiseClass()
{
    // A local static is emitted here, before the string.
    static const TUnk7F1C2378Pair s_aRecoilTasks[5] = {
        {7, 0.0f}, {9, 0.8f}, {0x99, 1.67f}, {0, 0.0f}, {5, 3.0f},
    };
    g_oUnk8012C884.m_iUnk0 = 0x88;
    g_oUnk8012C884.Get(0x88)->Unk7F1C27E4(0x88, s_aRecoilTasks, 5, &lbl_801981B0, 1, "GorillaSchedule_Recoil");
}

void AGorillaSchedule::DeinitialiseClass() {}

TBOOL AGorillaSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    TINT iId = a_iUnk;
    m_pUnk18->m_fUnkC = 0.0f;

    switch (iId) {
    case 4:
    case 5:
    case 9:
    case 0xF:
    case 0x99: {
        AAIBehaviour *pBehaviour = (AAIBehaviour *)m_pUnk20;
        return pBehaviour->Unk7F1B9C20(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, iId);
    }
    default:
        return AAISchedule::Unk7F1C0EC0(iId);
    }
}

void AGorillaSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    if (a_iUnk == 9 || a_iUnk == 0x99) {
        if (Unk7F1A9AEC()) {
            Unk7F1C0C58(a_iUnk, 0);
            return;
        }
    } else {
        AAISchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
    }
}

void AGorillaSchedule::Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk)
{
    AAISchedule::Unk7F1C0C58(a_iUnk, a_bUnk);
}

void AGorillaSchedule::Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk)
{
    AAISchedule::Unk7F1C0B78(a_iUnk, a_bUnk);
}

TBOOL AGorillaSchedule::Unk7F1A9AEC()
{
    TBOOL bResult = 0;
    TFLOAT fValue = m_pUnk18->m_pUnk4 ? (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : 0.0f;

    if (!(fValue <= 0.0f)) {
        TFLOAT fLimit = m_pUnk18->m_fUnkC;
        TFLOAT fCurrent = m_pUnk18->m_pUnk4 ? (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : 0.0f;
        if (!(fLimit <= fCurrent))
            bResult = 1;
    }
    return bResult;
}

void *AGorillaSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk8012C884.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk8012C884.m_iUnk0 + 1);
    if (bInRange)
        return g_oUnk8012C884.Get(a_iUnk);
    return AAISchedule::Unk7F1C1D6C(a_iUnk);
}

TClass AGorillaSchedule::ms_oClass("AGorillaSchedule", &AAISchedule::ms_oClass,
                                   AGorillaSchedule::CreateTObject,
                                   AGorillaSchedule::CreateTObjectInPlace,
                                   AGorillaSchedule::InitialiseClass,
                                   AGorillaSchedule::DeinitialiseClass,
                                   0x10000, sizeof(AGorillaSchedule), 4);

TUnk7F1C27E4Table<1> g_oUnk8012C884;
