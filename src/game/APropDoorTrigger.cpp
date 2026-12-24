// Unit 0x7F140E5C-0x7F1412E4 (was game/Unk7F140E5C.cpp): APropDoorTrigger
// (include/game/APropDoorTrigger.h).

#include <new>
// TRenderName.h has an unused inline function with the "[ERROR]" string
// that the original emits after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropDoorTrigger.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(APropDoorTrigger, APropDoor, 0x10000, 16);

APropDoorTrigger::APropDoorTrigger() : m_fUnk1A0(0.0f), m_fUnk1A4(0.0f), m_iUnk1A8(0)
{
}

APropDoorTrigger::~APropDoorTrigger() {}

void APropDoorTrigger::Unk7F0828CC(AEntityParams *a_pProperties)
{
    APropDoor::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069C10(m_fUnk1A0, "Delay");
    a_pProperties->Unk7F069F8C(m_strUnk1AC, "PermanentTrigger");
}

void APropDoorTrigger::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropDoor::Unk7F082B5C(a_fDeltaTime);
    if (m_ucUnkB8 & 0x10) {
        switch (m_iUnk170) {
        case 0:
            m_fUnk1A4 = m_fUnk1A0;
            break;
        case 1:
            if (m_iUnk1A8 == 0) {
                m_fUnk1A4 -= a_fDeltaTime;
                if (m_fUnk1A4 <= 0.0f)
                    APropDoor::Unk7F13F93C();
            }
            break;
        case 2:
            m_iUnk174 = 1;
            break;
        }
    }
}

void APropDoorTrigger::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk174 == 1) {
        APropDoor::Unk7F13F9B4();
        if (a_pUnk) {
            const TString8 &oThis = m_strUnk1AC.GetString8();
            TINT iResult;
            {
                TPString8 strOther;
                strOther = a_pUnk->m_strUnkB4;
                const TString8 &oOther = strOther.GetString8();
                iResult = oThis.CompareNoCase(oOther.m_pBuffer, -1);
            }
            if (iResult == 0)
                m_iUnk1A8 = 1;
        }
    }
}
