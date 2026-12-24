// Unit 0x7F1C2F6C-0x7F1C5420: ASubquestItemManager.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/ALevelWorldView.h"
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

// The entry at a_rIterator (null for the end).
static inline ASubquestItem *Get(const ASubquestItemManager::Iterator &a_rIterator)
{
    if (a_rIterator.m_iIndex < 0)
        return TNULL;
    return &a_rIterator.m_poArray->m_pData[a_rIterator.m_iIndex];
}

// Adds an entry to the sorted table (after any with the same number).
static inline void AddEntry(TUnk80195D08Table &a_rTable, TINT a_iNumber, const TUnk80195D08Info &a_rcInfo)
{
    TBOOL bNotUnique = TFALSE;
    ASubquestItem oEntry(a_iNumber, a_rcInfo);
    a_rTable.Insert(a_rTable.FindInsertionPoint(oEntry, bNotUnique), oEntry);
}

ASubquestItemManager::ASubquestItemManager() : m_oUnk4(10, 0), m_iCurrentItem(11)
{
    InitItems();
}

ASubquestItemManager::~ASubquestItemManager()
{
}

void ASubquestItemManager::InitItems()
{
    TUnk80195D08Info oInfo;

    oInfo.m_szName = "GhostRat";
    oInfo.m_uiColour = 0x28E500FF;
    AddEntry(m_oUnk4, 0, oInfo);
    oInfo.m_szName = "GhostRat";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 1, oInfo);
    oInfo.m_szName = "zombie";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 2, oInfo);
    oInfo.m_szName = "fairy";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 3, oInfo);
    oInfo.m_szName = "resistance_fighter";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 4, oInfo);
    oInfo.m_szName = "prism";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 5, oInfo);
    oInfo.m_szName = "generator";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 6, oInfo);
    oInfo.m_szName = "ghost_pirate";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 7, oInfo);
    oInfo.m_szName = "goddard";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 8, oInfo);
    oInfo.m_szName = "lever";
    oInfo.m_uiColour = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 9, oInfo);
}

TINT ASubquestItemManager::GetTokenTotal()
{
    TINT iTotal = 0;
    for (TINT i = 0; i < 4; i++)
        iTotal += APlayerManager::ms_pSingleton->GetPlayer(i)->m_iUnk4DC;
    return iTotal;
}

void ASubquestItemManager::ClearTokens()
{
    for (TINT i = 0; i < 4; i++)
        APlayerManager::ms_pSingleton->GetPlayer(i)->m_iUnk4DC = 0;
}

T2GUITextureSection *ASubquestItemManager::GetIcon()
{
    if (m_iCurrentItem != 11) {
        Iterator it = m_oUnk4.Find(ASubquestItem(m_iCurrentItem));
        return Unk7F2AECAC(Get(it)->m_oUnk4.m_szName);
    }
    return TNULL;
}

TINT ASubquestItemManager::GetIconColour()
{
    if (m_iCurrentItem != 11) {
        Iterator it = m_oUnk4.Find(ASubquestItem(m_iCurrentItem));
        return Get(it)->m_oUnk4.m_uiColour;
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
