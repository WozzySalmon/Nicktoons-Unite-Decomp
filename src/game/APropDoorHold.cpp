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
    m_iUnk170 = 3;
    for (TINT i = 0; i < 2; i++) {
        m_afUnk1A0[i] = -1.0f;
        m_apUnk1A8[i] = TNULL;
    }
}

APropDoorHold::~APropDoorHold() {}

void APropDoorHold::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    APropDoor::Unk7F0828CC(a_pProperties);

    TUnk7F0699C0 *pProperty = a_pProperties->Unk7F0699C0("ChildTriggers");
    if (!pProperty)
        return;

    if (pProperty->m_iUnk08 == 7) {
        const char **pValues = pProperty->m_pUnk10;
        for (TINT i = 0; i < pProperty->m_iUnk0C && i <= 1; i++) {
            ANTEntityManager *pMgr = ANTEntityManager::ms_pSingleton;
            {
                TPString8 strName = TPString8::Create(TUnk80196050::GetTPString8Pool(), pValues[i], 0);
                m_apUnk1A8[i] = pMgr->Unk7F081A3C(strName);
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
            TPString8 strName = TPString8::Create(TUnk80196050::GetTPString8Pool(), (const char *)pProperty->m_pUnk10, 0);
            m_apUnk1A8[0] = pMgr->Unk7F081A3C(strName);
        }
        if (m_apUnk1A8[0])
            m_iUnk1B0++;
    }
}

void APropDoorHold::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    TINT i;
    if (a_pUnk) {
        const TClass *pClass = &APropSwitchPressure::ms_oClass;
        if (a_pUnk->GetClass()->IsA(pClass)) {
            for (i = 0; i < m_iUnk1B0; i++) {
                TPString8 strChild = m_apUnk1A8[i]->m_strUnkB4;
                TPString8 strOther = a_pUnk->m_strUnkB4;
                TINT iCompare = strChild.GetString8().CompareNoCase(strOther.GetString8().m_pBuffer, -1);
                if (iCompare == 0)
                    m_afUnk1A0[i] = g_fUnk80197FF0;
            }
        }
    }

    TBOOL bAllHeld = TTRUE;
    for (i = 0; i < m_iUnk1B0; i++) {
        if (!(m_afUnk1A0[i] > 0.0f)) {
            bAllHeld = TFALSE;
            break;
        }
    }

    switch (m_iUnk170) {
    case 2:
        if (bAllHeld == TTRUE)
            Unk7F13FA54(g_strUnk80196E74);
        break;
    case 3:
        if (bAllHeld == TTRUE)
            Unk7F13F9B4();
        break;
    }
}
void APropDoorHold::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropDoor::Unk7F082B5C(a_fDeltaTime);

    TBOOL bHeld = TFALSE;
    TINT i = 0;
    if (i < m_iUnk1B0 && m_apUnk1A8[0]) {
        TINT iCount = m_iUnk1B0;
        ANTWorldEntity **ppEntities = m_apUnk1A8;
        do {
            if ((*ppEntities)->m_ucUnkB8 & 0x10) {
                bHeld = TTRUE;
                break;
            }
            i++;
            ppEntities++;
        } while (i < iCount && *ppEntities);
    }

    if (!bHeld || m_iUnk170 != 1)
        return;

    TFLOAT *pTimes = m_afUnk1A0;
    for (TINT j = 0; j < m_iUnk1B0; j++) {
        *pTimes -= a_fDeltaTime;
        pTimes++;
    }

    TBOOL bAllExpired = TTRUE;
    for (TINT k = 0; k < m_iUnk1B0; k++) {
        if (!(*(m_afUnk1A0 + k) > 0.0f)) {
            bAllExpired = TFALSE;
            break;
        }
    }
    if (!bAllExpired)
        Unk7F13F93C();
}
