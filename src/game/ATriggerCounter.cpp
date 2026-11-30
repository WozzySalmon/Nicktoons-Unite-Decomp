// Unit 0x7F155BD0-0x7F15648C (was game/Unk7F155BD0.cpp): ATriggerCounter
// (include/game/ATriggerCounter.h).

#include <new>
// TRenderName.h's inline SetName gives the "" and "[ERROR]" strings that
// precede this unit's property names in .rodata.
#include "toshi/TRenderName.h"
#include "game/ATriggerCounter.h"
#include "game/APlayerEntity.h"
#include "game/TUnk801959B8.h"
#include "game/TUnk80195958.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195D08.h"
#include "game/TUnk80195D14.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(ATriggerCounter, ANTWorldEntity, 0x10000, 16);

// fn_7F1C53B8 maps the string property "CounterType" to a number, 0xB when
// no name matches.
TINT Unk7F1C53B8(const TCHAR *a_szName) __asm__("fn_7F1C53B8");

ATriggerCounter::ATriggerCounter()
    : m_iCounter(0)
    , m_pActivator(TNULL)
    , m_iUnk1B0(0)
    , m_bShowCounterHud(TFALSE)
    , m_iCounterType(0)
{
}

ATriggerCounter::~ATriggerCounter()
{
}

void ATriggerCounter::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    TUnk7F13ED24::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069F8C(m_strActivator, "Activator");
    a_pProperties->Unk7F069AA8(m_iCounter, "Counter");
    m_iUnkE4 = m_iCounter;
    a_pProperties->Unk7F069CC4(m_bShowCounterHud, "ShowCounterHud");
    TUnk7F0699C0 *pProperty = a_pProperties->Unk7F0699C0("StartTargets");
    if (pProperty && pProperty->m_iUnk08 == 7) {
        TINT iCount = 0;
        const TCHAR **pNames = pProperty->m_pUnk10;
        TString8 *pTarget = m_aStartTargets;
        while (iCount < pProperty->m_iUnk0C && iCount + 1 <= 0x20) {
            *pTarget++ = *pNames++;
            iCount++;
        }
    }
    const TCHAR *szCounterType = "";
    a_pProperties->Unk7F069ED8(szCounterType, "CounterType");
    m_iCounterType = Unk7F1C53B8(szCounterType);
    if (m_iCounterType == 0xB)
        m_iCounterType = 0;
}

void ATriggerCounter::Unk7F084654()
{
    TINT i;
    ANTEntityManager *pSingleton;
    m_pActivator = ANTEntityManager::ms_pSingleton->Unk7F081A3C(m_strActivator);
    for (i = 0; i < 0x21; i++) {
        if (m_aStartTargets[i] && m_aStartTargets[i].m_iStrLen) {
            pSingleton = ANTEntityManager::ms_pSingleton;
            TPString8 strName = TPString8::Create(TUnk80196050::GetTPString8Pool(), m_aStartTargets[i]);
            m_apTargets[i] = pSingleton->Unk7F081A3C(strName);
        } else {
            m_apTargets[i] = TNULL;
        }
    }
}

TBOOL ATriggerCounter::Unk7F156304()
{
    switch (m_iCounterType) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
        return TTRUE;
    default:
        return TFALSE;
    }
}

void ATriggerCounter::Unk7F156338(TBOOL a_bShow)
{
    m_bShowCounterHud = a_bShow;
    TUnk801959B8 *pHud = TUnk80195958::ms_pSingleton->m_pUnk60;
    if (a_bShow) {
        pHud->Unk7F01AEE8();
        pHud->Unk7F01A8DC(1);
    } else {
        pHud->Unk7F01AB14(1);
        TUnk80195D08::ms_pSingleton->Unk7F1C50C4();
    }
}

void ATriggerCounter::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (!a_pUnk)
        return;

    if (a_pUnk == m_pActivator) {
        if (m_iUnk1B0 == 0) {
            m_iUnk1B0 = 1;
            TUnk80195D08::ms_pSingleton->m_iUnk14 = m_iCounterType;
            TUnk80195D08::ms_pSingleton->Unk7F1C50C4();
            if (m_bShowCounterHud) {
                TUnk80195958::ms_pSingleton->m_pUnk60->Unk7F01AA38(0);
                Unk7F156338(1);
            }
            TINT i = 0;
            if (m_apTargets[0]) {
                ANTWorldEntity **ppTarget = m_apTargets;
                do {
                    (*ppTarget)->Unk7F08467C(this, TNULL);
                    ppTarget++;
                    i++;
                    if (i > 0x20)
                        return;
                } while (*ppTarget);
            }
        }
    } else if (m_iUnk1B0 == 1) {
        TINT i;
        TString8 *pName = m_aUnkE8;
        for (i = 0; i < 0x10 && pName->m_iStrLen; i++, pName++) {
            TPString8 strOther = a_pUnk->m_strUnkB4;
            const TString8 &oOther = strOther.GetString8();
            if (pName->CompareNoCase(oOther.m_pBuffer, -1) == 0)
                break;
        }
        if (i < 0x10 && !pName->m_iStrLen) {
            TPString8 strOther = a_pUnk->m_strUnkB4;
            const TString8 &oOther = strOther.GetString8();
            m_aUnkE8[i] = oOther.m_pBuffer;
        }
        m_iCounter--;
        TUnk80195D14::ms_pSingleton->GetPlayer(0)->m_iUnk4DC++;
        if (m_bShowCounterHud)
            TUnk80195958::ms_pSingleton->m_pUnk60->Unk7F01AEE8();
        if (m_iCounter == 0) {
            TUnk7F13ED24::Unk7F13F230(this);
            if (!Unk7F156304())
                Unk7F156338(0);
            else if (m_bShowCounterHud)
                TUnk80195958::ms_pSingleton->m_pUnk60->Unk7F01AA38(1);
        }
    }
}
