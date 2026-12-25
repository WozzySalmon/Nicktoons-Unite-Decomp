// Unit 0x7F155BD0-0x7F15648C (was game/ATriggerCounter.cpp): ATriggerCounter
// (include/game/ATriggerCounter.h).

#include <new>
// TRenderName.h's inline SetName gives the "" and "[ERROR]" strings that
// precede this unit's property names in .rodata.
#include "toshi/TRenderName.h"
#include "game/ATriggerCounter.h"
#include "game/APlayerEntity.h"
#include "game/ACounterHudElement.h"
#include "game/ANickToonsWorldState.h"
#include "game/ANTEntityManager.h"
#include "game/ASubquestItemManager.h"
#include "game/APlayerManager.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(ATriggerCounter, ANTWorldEntity, 0x10000, 16);

// GetItemByName maps the string property "CounterType" to a number, 0xB when
// no name matches.
TINT GetItemByName(const TCHAR *a_szName);

ATriggerCounter::ATriggerCounter()
    : m_iCounter(0)
    , m_pActivator(TNULL)
    , m_iCounting(0)
    , m_bShowCounterHud(TFALSE)
    , m_iCounterType(0)
{
}

ATriggerCounter::~ATriggerCounter()
{
}

void ATriggerCounter::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
    a_pProperties->GetString(m_strActivator, "Activator");
    a_pProperties->GetInt(m_iCounter, "Counter");
    m_iStartCounter = m_iCounter;
    a_pProperties->GetIntAsBool(m_bShowCounterHud, "ShowCounterHud");
    AEntityParam *pProperty = a_pProperties->FindParam("StartTargets");
    if (pProperty && pProperty->m_iType == 7) {
        const TCHAR **pNames = pProperty->m_pNames;
        TINT iCount = 0;
        while (iCount < pProperty->m_iCount && iCount + 1 <= 0x20) {
            m_aStartTargets[iCount] = pNames[iCount];
            iCount++;
        }
    }
    const TCHAR *szCounterType = "";
    a_pProperties->GetString(szCounterType, "CounterType");
    m_iCounterType = GetItemByName(szCounterType);
    if (m_iCounterType == 0xB)
        m_iCounterType = 0;
}

void ATriggerCounter::PostCreate()
{
    TINT i;
    ANTEntityManager *pSingleton;
    m_pActivator = ANTEntityManager::ms_pSingleton->FindEntity(m_strActivator);
    for (i = 0; i < 0x21; i++) {
        if (m_aStartTargets[i] && m_aStartTargets[i].Length()) {
            pSingleton = ANTEntityManager::ms_pSingleton;
            TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), m_aStartTargets[i]);
            m_apTargets[i] = pSingleton->FindEntity(strName);
        } else {
            m_apTargets[i] = TNULL;
        }
    }
}

void ATriggerCounter::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (!a_pActivator)
        return;

    if (a_pActivator == m_pActivator) {
        if (m_iCounting == 0) {
            m_iCounting = 1;
            ASubquestItemManager::ms_pSingleton->m_iCurrentItem = m_iCounterType;
            ASubquestItemManager::ms_pSingleton->ClearTokens();
            if (m_bShowCounterHud) {
                ANickToonsWorldState::ms_pSingleton->m_pCounterHud->ShowComplete(0);
                ShowCounterHud(1);
            }
            TINT i = 0;
            if (m_apTargets[0]) {
                ANTWorldEntity **ppTarget = m_apTargets;
                do {
                    (*ppTarget)->OnTriggered(this, TNULL);
                    ppTarget++;
                    i++;
                    if (i > 0x20)
                        return;
                } while (*ppTarget);
            }
        }
    } else if (m_iCounting == 1) {
        // Each entity counts once: its name is kept in the first free slot.
        TINT i;
        for (i = 0; i < 16 && m_astrTriggerNames[i].Length(); i++) {
            if (m_astrTriggerNames[i].CompareNoCase(TPString8(a_pActivator->m_strEntityName).GetString(), -1) == 0)
                return;
        }
        if (i < 16)
            m_astrTriggerNames[i] = TPString8(a_pActivator->m_strEntityName).GetString();
        m_iCounter--;
        APlayerManager::ms_pSingleton->GetPlayer(0)->m_iTokens++;
        if (m_bShowCounterHud)
            ANickToonsWorldState::ms_pSingleton->m_pCounterHud->UpdateCounter();
        if (m_iCounter == 0) {
            ATriggerUtil::TriggerAllTargets(this);
            if (!HasHud())
                ShowCounterHud(0);
            else if (m_bShowCounterHud)
                ANickToonsWorldState::ms_pSingleton->m_pCounterHud->ShowComplete(1);
        }
    }
}

TBOOL ATriggerCounter::HasHud()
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

void ATriggerCounter::ShowCounterHud(TBOOL a_bShow)
{
    m_bShowCounterHud = a_bShow;
    ACounterHudElement *pHud = ANickToonsWorldState::ms_pSingleton->m_pCounterHud;
    if (a_bShow) {
        pHud->UpdateCounter();
        pHud->ShowCounter(1);
    } else {
        pHud->StartFadeOut(1);
        ASubquestItemManager::ms_pSingleton->ClearTokens();
    }
}
