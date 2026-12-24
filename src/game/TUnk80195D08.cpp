// Unit 0x7F1C2F6C-0x7F1C5420: TUnk80195D08.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/TUnk80195918.h"
#include "game/TUnk80195960.h"
#include "game/AApplication.h"
#include "game/TUnk7F1C27E4.h"
#include "game/TUnk7F1C2928.h"
#include "game/TUnk80195D08.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk80195D14.h"
#include "game/AAINetwork.h"
#include "game/TUnk801956B4.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/TUnk8019565C.h"
#include "game/APlayerInputComponent.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk8019599C.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195D1C.h"
#include "toshi/TUtil.h"
#include "game/TUnk801956A0.h"
#include "toshi/TMath.h"

// The entry at a_rIterator (null for the end).
static inline TUnk80195D08Entry *Get(const TUnk80195D08::Iterator &a_rIterator)
{
    if (a_rIterator.m_iIndex < 0)
        return TNULL;
    return &a_rIterator.m_poArray->m_pData[a_rIterator.m_iIndex];
}

// Adds an entry to the sorted table (after any with the same number).
static inline void AddEntry(TUnk80195D08Table &a_rTable, TINT a_iNumber, const TUnk80195D08Info &a_rcInfo)
{
    TBOOL bNotUnique = TFALSE;
    TUnk80195D08Entry oEntry(a_iNumber, a_rcInfo);
    a_rTable.Insert(a_rTable.FindInsertionPoint(oEntry, bNotUnique), oEntry);
}

TUnk80195D08::TUnk80195D08() : m_oUnk4(10, 0), m_iUnk14(11)
{
    InitItems();
}

TUnk80195D08::~TUnk80195D08()
{
}

void TUnk80195D08::InitItems()
{
    TUnk80195D08Info oInfo;

    oInfo.m_pUnk0 = "GhostRat";
    oInfo.m_uiUnk4 = 0x28E500FF;
    AddEntry(m_oUnk4, 0, oInfo);
    oInfo.m_pUnk0 = "GhostRat";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 1, oInfo);
    oInfo.m_pUnk0 = "zombie";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 2, oInfo);
    oInfo.m_pUnk0 = "fairy";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 3, oInfo);
    oInfo.m_pUnk0 = "resistance_fighter";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 4, oInfo);
    oInfo.m_pUnk0 = "prism";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 5, oInfo);
    oInfo.m_pUnk0 = "generator";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 6, oInfo);
    oInfo.m_pUnk0 = "ghost_pirate";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 7, oInfo);
    oInfo.m_pUnk0 = "goddard";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 8, oInfo);
    oInfo.m_pUnk0 = "lever";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    AddEntry(m_oUnk4, 9, oInfo);
}

TINT TUnk80195D08::GetTokenTotal()
{
    TINT iTotal = 0;
    for (TINT i = 0; i < 4; i++)
        iTotal += TUnk80195D14::ms_pSingleton->GetPlayer(i)->m_iUnk4DC;
    return iTotal;
}

void TUnk80195D08::ClearTokens()
{
    for (TINT i = 0; i < 4; i++)
        TUnk80195D14::ms_pSingleton->GetPlayer(i)->m_iUnk4DC = 0;
}

T2GUITextureSection *TUnk80195D08::GetIcon()
{
    if (m_iUnk14 != 11) {
        Iterator it = m_oUnk4.Find(TUnk80195D08Entry(m_iUnk14));
        return Unk7F2AECAC(Get(it)->m_oUnk4.m_pUnk0);
    }
    return TNULL;
}

TINT TUnk80195D08::GetIconColour()
{
    if (m_iUnk14 != 11) {
        Iterator it = m_oUnk4.Find(TUnk80195D08Entry(m_iUnk14));
        return Get(it)->m_oUnk4.m_uiUnk4;
    }
    return 0;
}

// The ten names of the sub-quest tokens.
const TCHAR *s_apszSubQuestTokenNames[10] = {
    "SUBQUESTTOKEN", "GHOSTRAT", "ZOMBIE", "FAIRY", "RESISTANCE_FIGHTER",
    "PRISM", "GENERATOR", "GHOST_PIRATE", "GODDARD", "LEVER",
};

TINT GetItemByName(const TCHAR *a_szName) __asm__("fn_7F1C53B8");

// The number of the item named a_szName, or 11 for none.
TINT GetItemByName(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 10; i++) {
        if (TStringManager::String8CompareNoCase(s_apszSubQuestTokenNames[i], a_szName, -1) == 0)
            return i;
    }
    return 11;
}
