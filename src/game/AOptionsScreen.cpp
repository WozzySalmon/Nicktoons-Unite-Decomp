// Unit 0x7F009F24-0x7F00A4E0: AOptionsScreen, the main menu's options screen
// (include/game/AMainMenuScreen.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/AMainMenuScreen.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/AFonts.h"
#include "game/AHudData.h"
#include "game/AWeaponManager.h"
#include "game/ALivesManager.h"
#include "toshi/T2Locale.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ALocaleString.h"

// The fourth option.
extern TINT g_iRibbonShotCheat;

AOptionsScreen::AOptionsScreen(AFrontEndMainMenuState *a_pState)
    : AMainMenuScreen(a_pState, 5)
{
    m_iStep = 2;
}

void CheatScreenLeaveCallback(void *a_pData);

void AOptionsScreen::Open()
{
    AHudMenuColours *pLook = AHudData::ms_pSingleton->m_pColours;
    AGUIMenuToggleRecord oEntry;
    oEntry.m_pFont = g_pMediumFont;
    oEntry.m_pMaterial = T2GUITextureSectionManager::GetTextureSection("HighlightBarMenu");
    oEntry.m_uiColour = (TINT)(pLook->m_afColour[0] * 255.0f) << 24 |
                        (TINT)(pLook->m_afColour[1] * 255.0f) << 16 |
                        (TINT)(pLook->m_afColour[2] * 255.0f) << 8 | 0xFF;
    oEntry.m_wszOn = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_YES);
    oEntry.m_wszOff = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_NO);
    oEntry.m_fPictureWidth = 450.0f;
    oEntry.m_fWidth = pLook->m_fEntryWidth;
    oEntry.m_fMargin = pLook->m_fMargin;
    oEntry.m_fTextScale = pLook->m_fTextScale;
    oEntry.m_fHeightScale = pLook->m_fHeightScale;

    TINT aiTexts[4] = { ALocaleString::FE_MENU_INFLIVES, ALocaleString::FE_MENU_INFPOWER, ALocaleString::FE_MENU_GIVEALLWEAPONS, ALocaleString::FE_MENU_SUPERSLAM };
    for (TINT i = 0; i <= 3; i++) {
        m_aEntries[i].m_pScreen = this;
        m_aEntries[i].m_iIndex = i;
        oEntry.m_wszTitle = T2Locale::ms_pSingleton->GetString(aiTexts[i]);
        m_apToggles[i] = m_pMenu->AddToggleEntry(oEntry, TNULL, &m_aEntries[i]);
    }
    ShowValues();

    m_pSelf = this;
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_DONE), CheatScreenLeaveCallback, &m_pSelf, 0, -1.0f, -1.0f);
    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);

    AMainMenuScreen::Open();
}

AOptionsScreen::~AOptionsScreen()
{
}

void AOptionsScreen::ShowValues()
{
    if (ALivesManager::ms_bInfiniteLives) {
        m_apToggles[0]->SetValue(0, 0);
        m_aiOldValues[0] = 0;
    } else {
        m_apToggles[0]->SetValue(1, 0);
        m_aiOldValues[0] = 1;
    }
    if (g_iInfinitePower) {
        m_apToggles[1]->SetValue(0, 0);
        m_aiOldValues[1] = 0;
    } else {
        m_apToggles[1]->SetValue(1, 0);
        m_aiOldValues[1] = 1;
    }
    if (AWeaponManager::ms_pSingleton->m_iUnlockAllCheat) {
        m_apToggles[2]->SetValue(0, 0);
        m_aiOldValues[2] = 0;
    } else {
        m_apToggles[2]->SetValue(1, 0);
        m_aiOldValues[2] = 1;
    }
    if (g_iRibbonShotCheat) {
        m_apToggles[3]->SetValue(0, 0);
        m_aiOldValues[3] = 0;
    } else {
        m_apToggles[3]->SetValue(1, 0);
        m_aiOldValues[3] = 1;
    }
}

void AOptionsScreen::StoreValues()
{
    ALivesManager::SetInfiniteLives(m_apToggles[0]->m_iValue == 0);
    g_iInfinitePower = m_apToggles[1]->m_iValue == 0;
    AWeaponManager::ms_pSingleton->SetUnlockAllCheat(m_apToggles[2]->m_iValue == 0);
    g_iRibbonShotCheat = m_apToggles[3]->m_iValue == 0;
}

void AOptionsScreen::Close()
{
}

void AOptionsScreen::Update(TFLOAT a_fDeltaTime)
{
    StoreValues();

    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iStep = 0;

    switch (m_iStep) {
    case 0:
        m_apToggles[0]->SetValue(m_aiOldValues[0], 0);
        m_apToggles[1]->SetValue(m_aiOldValues[1], 0);
        m_apToggles[2]->SetValue(m_aiOldValues[2], 0);
        m_apToggles[3]->SetValue(m_aiOldValues[3], 0);
        StoreValues();
        SwitchTo(new AUnlocksScreen(m_pState));
        break;
    case 1:
        SwitchTo(new AUnlocksScreen(m_pState));
        break;
    }
}

void AOptionsScreen::OnDeactivate()
{
}

void AOptionsScreen::OnActivate()
{
}

TBOOL AOptionsScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

// The leave entry's callback: a_pData is the screen's m_pSelf.
void CheatScreenLeaveCallback(void *a_pData)
{
    (*static_cast<AOptionsScreen **>(a_pData))->m_iStep = 1;
}
