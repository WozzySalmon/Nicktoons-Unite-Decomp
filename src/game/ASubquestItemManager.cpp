// Unit 0x7F1C2F6C-0x7F1C5420: ASubquestItemManager.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/ALevelWorld.h"
#include "game/ACameraController.h"
#include "game/AApplication.h"
#include "game/AAIScheduleManager.h"
#include "game/AAITargetRegistry.h"
#include "game/ASubquestItemManager.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerManager.h"
#include "game/AAINetwork.h"
#include "game/AJoinManager.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/AHudData.h"
#include "game/APlayerInputComponent.h"
#include "game/ALivesManager.h"
#include "game/AGameplayData.h"
#include "toshi/TStringManager.h"
#include "game/ATokenManager.h"
#include "toshi/TUtil.h"
#include "game/AInputDeviceManager.h"
#include "toshi/TMath.h"
#include "game/T2GUITextureSectionManager.h"

template <> ASubquestItemManager *TSingleton<ASubquestItemManager>::ms_pSingleton = TNULL;

// The entry at a_rIterator (null for the end).
static inline ASubquestItem *Get(const ASubquestItemManager::Iterator &a_rIterator)
{
    if (a_rIterator.m_iIndex < 0)
        return TNULL;
    return &a_rIterator.m_poArray->m_pData[a_rIterator.m_iIndex];
}

// Adds an entry to the sorted table (after any with the same number).
static inline void AddEntry(ASubquestItemTable &a_rTable, TINT a_iNumber, const ASubquestItemInfo &a_rcInfo)
{
    TBOOL bNotUnique = TFALSE;
    ASubquestItem oEntry(a_iNumber, a_rcInfo);
    a_rTable.Insert(a_rTable.FindInsertionPoint(oEntry, bNotUnique), oEntry);
}

ASubquestItemManager::ASubquestItemManager() : m_oItems(10, 0), m_iCurrentItem(11)
{
    InitItems();
}

ASubquestItemManager::~ASubquestItemManager()
{
}

void ASubquestItemManager::InitItems()
{
    ASubquestItemInfo oInfo;

    oInfo.m_szName = "GhostRat";
    oInfo.m_uiColour = 0x28E500FF;
    AddEntry(m_oItems, 0, oInfo);
    oInfo.m_szName = "GhostRat";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oItems, 1, oInfo);
    oInfo.m_szName = "zombie";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oItems, 2, oInfo);
    oInfo.m_szName = "fairy";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oItems, 3, oInfo);
    oInfo.m_szName = "resistance_fighter";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oItems, 4, oInfo);
    oInfo.m_szName = "prism";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oItems, 5, oInfo);
    oInfo.m_szName = "generator";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oItems, 6, oInfo);
    oInfo.m_szName = "ghost_pirate";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oItems, 7, oInfo);
    oInfo.m_szName = "goddard";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oItems, 8, oInfo);
    oInfo.m_szName = "lever";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oItems, 9, oInfo);
}

TINT ASubquestItemManager::GetTokenTotal()
{
    TINT iTotal = 0;
    for (TINT i = 0; i < 4; i++)
        iTotal += APlayerManager::ms_pSingleton->GetPlayer(i)->m_iTokens;
    return iTotal;
}

void ASubquestItemManager::ClearTokens()
{
    for (TINT i = 0; i < 4; i++)
        APlayerManager::ms_pSingleton->GetPlayer(i)->m_iTokens = 0;
}

T2GUITextureSection *ASubquestItemManager::GetIcon()
{
    if (m_iCurrentItem != 11) {
        Iterator it = m_oItems.Find(ASubquestItem(m_iCurrentItem));
        return T2GUITextureSectionManager::GetTextureSection(Get(it)->m_oInfo.m_szName);
    }
    return TNULL;
}

TINT ASubquestItemManager::GetIconColour()
{
    if (m_iCurrentItem != 11) {
        Iterator it = m_oItems.Find(ASubquestItem(m_iCurrentItem));
        return Get(it)->m_oInfo.m_uiColour;
    }
    return 0;
}

// The ten names of the sub-quest tokens.
const TCHAR *s_apszSubQuestTokenNames[10] = {
    "SUBQUESTTOKEN", "GHOSTRAT", "ZOMBIE", "FAIRY", "RESISTANCE_FIGHTER",
    "PRISM", "GENERATOR", "GHOST_PIRATE", "GODDARD", "LEVER",
};

TINT GetItemByName(const TCHAR *a_szName);

// The number of the item named a_szName, or 11 for none.
TINT GetItemByName(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 10; i++) {
        if (TStringManager::String8CompareNoCase(s_apszSubQuestTokenNames[i], a_szName, -1) == 0)
            return i;
    }
    return 11;
}
