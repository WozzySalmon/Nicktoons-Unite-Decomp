// Unit 0x7F140E5C-0x7F1412E4 (was game/APropDoorTrigger.cpp): APropDoorTrigger
// (include/game/APropDoorTrigger.h).

#include <new>
// TRenderName.h has an unused inline function with the "[ERROR]" string
// that the original emits after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropDoorTrigger.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(APropDoorTrigger, APropDoor, 0x10000, 16);

APropDoorTrigger::APropDoorTrigger() : m_fDelay(0.0f), m_fTriggerDelayLeft(0.0f), m_iPermanentTrigger(0)
{
}

APropDoorTrigger::~APropDoorTrigger() {}

void APropDoorTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    APropDoor::ProcessParams(a_pProperties);
    a_pProperties->GetFloat(m_fDelay, "Delay");
    a_pProperties->GetString(m_strPermanentTrigger, "PermanentTrigger");
}

void APropDoorTrigger::Tick(TFLOAT a_fDeltaTime)
{
    APropDoor::Tick(a_fDeltaTime);
    if (m_ucEntityBits & 0x10) {
        switch (m_iDoorState) {
        case 0:
            m_fTriggerDelayLeft = m_fDelay;
            break;
        case 1:
            if (m_iPermanentTrigger == 0) {
                m_fTriggerDelayLeft -= a_fDeltaTime;
                if (m_fTriggerDelayLeft <= 0.0f)
                    APropDoor::Open();
            }
            break;
        case 2:
            m_iOpened = 1;
            break;
        }
    }
}

void APropDoorTrigger::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (m_iOpened == 1) {
        APropDoor::Close();
        if (a_pActivator) {
            const TString8 &oThis = m_strPermanentTrigger.GetString8();
            TINT iResult;
            {
                TPString8 strOther;
                strOther = a_pActivator->m_strEntityName;
                const TString8 &oOther = strOther.GetString8();
                iResult = oThis.CompareNoCase(oOther.m_pBuffer, -1);
            }
            if (iResult == 0)
                m_iPermanentTrigger = 1;
        }
    }
}
