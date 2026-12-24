// Unit 0x7F1401C0-0x7F140904 (will be game/APropDoorHold.cpp):
// APropDoorHold (include/game/APropDoorHold.h).

#include <new>
// TRenderName.h has an unused inline function with the "[ERROR] ... characters"
// string the original emits after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropDoorHold.h"
#include "game/APropSwitchPressure.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(APropDoorHold, APropDoor, 0x10000, 16);

extern TPString8 g_strUnk80196E74 __asm__("lbl_80196E74");
extern const TFLOAT g_fUnk80197FF0 __asm__("lbl_80197FF0");

APropDoorHold::APropDoorHold()
{
    m_iUnk1B0 = 0;
    m_iDoorState = 3;
    for (TINT i = 0; i < 2; i++) {
        m_afUnk1A0[i] = -1.0f;
        m_apUnk1A8[i] = TNULL;
    }
}

APropDoorHold::~APropDoorHold() {}

void APropDoorHold::ProcessParams(AEntityParams *a_pProperties)
{
    APropDoor::ProcessParams(a_pProperties);

    AEntityParam *pProperty = a_pProperties->FindParam("ChildTriggers");
    if (!pProperty)
        return;

    if (pProperty->m_iUnk08 == 7) {
        const char **pValues = pProperty->m_pUnk10;
        for (TINT i = 0; i < pProperty->m_iUnk0C && i <= 1; i++) {
            ANTEntityManager *pMgr = ANTEntityManager::ms_pSingleton;
            {
                TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), pValues[i], 0);
                m_apUnk1A8[i] = pMgr->FindEntity(strName);
            }
            if (!m_apUnk1A8[i]) {
                m_iUnk1B0--;
            } else {
                m_iUnk1B0++;
            }
        }
    } else {
        ANTEntityManager *pMgr = ANTEntityManager::ms_pSingleton;
        {
            TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), (const char *)pProperty->m_pUnk10, 0);
            m_apUnk1A8[0] = pMgr->FindEntity(strName);
        }
        if (m_apUnk1A8[0])
            m_iUnk1B0++;
    }
}

void APropDoorHold::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    TINT i;
    if (a_pUnk) {
        const TClass *pClass = &APropSwitchPressure::ms_oClass;
        if (a_pUnk->GetClass()->IsA(pClass)) {
            for (i = 0; i < m_iUnk1B0; i++) {
                TINT iCompare = TPString8(m_apUnk1A8[i]->m_strEntityName).GetString8().CompareNoCase(
                    TPString8(a_pUnk->m_strEntityName).GetString8().m_pBuffer, -1);
                if (iCompare == 0)
                    m_afUnk1A0[i] = g_fUnk80197FF0;
            }
        }
    }

    TBOOL bAllHeld = TTRUE;
    for (i = 0; i < m_iUnk1B0; i++) {
        if (m_afUnk1A0[i] <= 0.0f) {
            bAllHeld = TFALSE;
            break;
        }
    }

    switch (m_iDoorState) {
    case 3:
        if (bAllHeld == TTRUE)
            Close();
        break;
    case 2:
        if (bAllHeld == TTRUE)
            PlayDoorAnimation(g_strUnk80196E74);
        break;
    }
}
void APropDoorHold::Tick(TFLOAT a_fDeltaTime)
{
    APropDoor::Tick(a_fDeltaTime);

    TBOOL bHeld = TFALSE;
    for (TINT i = 0; i < m_iUnk1B0 && m_apUnk1A8.GetArray()[i]; i++) {
        if (m_apUnk1A8.GetArray()[i]->m_ucEntityBits & 0x10) {
            bHeld = TTRUE;
            break;
        }
    }

    if (!bHeld || m_iDoorState != 1)
        return;

    for (TINT j = 0; j < m_iUnk1B0; j++)
        m_afUnk1A0[j] -= a_fDeltaTime;

    TBOOL bAllExpired = TTRUE;
    for (TINT k = 0; k < m_iUnk1B0; k++) {
        if (m_afUnk1A0[k] <= 0.0f) {
            bAllExpired = TFALSE;
            break;
        }
    }
    if (!bAllExpired)
        Open();
}
