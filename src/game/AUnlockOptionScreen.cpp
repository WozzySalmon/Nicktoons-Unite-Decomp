// Unit 0x7F00DD40-0x7F00E174: AUnlockOptionScreen, an on/off option screen of the
// main menu (include/game/AMainMenuScreen.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/AMainMenuScreen.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/AFonts.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ALocaleString.h"

// The option's value: TTRUE when the toggle shows 0.
extern TINT g_iUseCutsceneModels;

AUnlockOptionScreen::AUnlockOptionScreen(AFrontEndMainMenuState *a_pState)
    : AMainMenuScreen(a_pState, 2)
{
    m_pToggle = TNULL;
    m_iStep = 2;
}

void BobColourLeaveCallback(void *a_pData);

void AUnlockOptionScreen::Open()
{
    for (TINT i = 0; i < 1; i++) {
        m_aEntries[i].m_pScreen = this;
        m_aEntries[i].m_iIndex = i;
    }

    AHudMenuColours *pLook = AHudData::ms_pSingleton->m_pColours;
    AGUIMenuToggleRecord oEntry;
    oEntry.m_pFont = g_pMediumFont;
    oEntry.m_pMaterial = T2GUITextureSectionManager::GetTextureSection("HighlightBarMenu");
    oEntry.m_uiColour = (TINT)(pLook->m_afColour[0] * 255.0f) << 24 |
                        (TINT)(pLook->m_afColour[1] * 255.0f) << 16 |
                        (TINT)(pLook->m_afColour[2] * 255.0f) << 8 | 0xFF;
    oEntry.m_wszTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_CHARACTERSKINS);
    oEntry.m_wszOn = T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_BONUS);
    oEntry.m_wszOff = T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_NORMAL);
    oEntry.m_fPictureWidth = 450.0f;
    oEntry.m_fWidth = pLook->m_fEntryWidth;
    oEntry.m_fMargin = pLook->m_fMargin;
    oEntry.m_fTextScale = pLook->m_fTextScale;
    oEntry.m_fHeightScale = pLook->m_fHeightScale;
    m_pToggle = m_pMenu->AddToggleEntry(oEntry, TNULL, &m_aEntries[0]);
    ShowValue();

    m_pSelf = this;
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_DONE), BobColourLeaveCallback, &m_pSelf, 0, -1.0f, -1.0f);
    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);

    AMainMenuScreen::Open();
}

AUnlockOptionScreen::~AUnlockOptionScreen()
{
}

void AUnlockOptionScreen::ShowValue()
{
    if (g_iUseCutsceneModels) {
        m_pToggle->SetValue(0, 1);
        m_iOldValue = 0;
    } else {
        m_pToggle->SetValue(1, 1);
        m_iOldValue = 1;
    }
}

void AUnlockOptionScreen::Close()
{
}

void AUnlockOptionScreen::Update(TFLOAT a_fDeltaTime)
{
    StoreValue();

    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iStep = 0;

    switch (m_iStep) {
    case 0:
        m_pToggle->SetValue(m_iOldValue, 1);
        StoreValue();
        SwitchTo(new AUnlocksScreen(m_pState));
        break;
    case 1:
        SwitchTo(new AUnlocksScreen(m_pState));
        break;
    }
}

void AUnlockOptionScreen::StoreValue()
{
    g_iUseCutsceneModels = m_pToggle->m_iValue == 0;
}

void AUnlockOptionScreen::OnDeactivate()
{
}

void AUnlockOptionScreen::OnActivate()
{
}

TBOOL AUnlockOptionScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

// The leave entry's callback: a_pData is the screen's m_pSelf.
void BobColourLeaveCallback(void *a_pData)
{
    (*static_cast<AUnlockOptionScreen **>(a_pData))->m_iStep = 1;
}
