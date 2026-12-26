// Unit 0x7F00A9AC-0x7F00ACE8: AUnlocksScreen, a three-entry screen of the
// main menu (include/game/AMainMenuScreen.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/AMainMenuScreen.h"
#include "game/AApplication.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "toshi/T2Locale.h"
#include "game/ALocaleString.h"

AUnlocksScreen::AUnlocksScreen(AFrontEndMainMenuState *a_pState)
    : AMainMenuScreen(a_pState, 3)
{
    m_iStep = 4;
}

void MainMenuEntryCallback(void *a_pData);

void AUnlocksScreen::Open()
{
    TINT iNumEnabled = 0;
    TUINT8 uiBits = g_oTheApp.m_pSaveFile->m_pSaveData->m_uiUnlocks;

    for (TINT i = 0; i < 3; i++) {
        if ((uiBits >> i) & 1)
            iNumEnabled++;
    }

    TINT aiTexts[3] = { ALocaleString::FE_MENU_CHARACTERSKINS, ALocaleString::FE_MENU_CONCEPTGALLERY, ALocaleString::FE_MENU_CHEATS };

    for (TINT i = 0; i < 3; i++) {
        m_aEntries[i].m_pScreen = this;
        m_aEntries[i].m_iIndex = i;

        AGUIMenuEntry *pEntry = m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(aiTexts[i]), MainMenuEntryCallback, &m_aEntries[i], 0, -1.0f, -1.0f);

        if (i + 1 <= iNumEnabled)
            pEntry->SetEnabled(TTRUE);
        else
            pEntry->SetEnabled(TFALSE);
    }

    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);
    AMainMenuScreen::Open();
}

AUnlocksScreen::~AUnlocksScreen()
{
}

void AUnlocksScreen::Close()
{
}

void AUnlocksScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iStep = 0;

    switch (m_iStep) {
    case 0:
        SwitchTo(new AExtrasScreen(m_pState));
        break;
    case 1:
        SwitchTo(new AUnlockOptionScreen(m_pState));
        break;
    case 2:
        SwitchTo(new AConceptArtScreen(m_pState));
        break;
    case 3:
        SwitchTo(new AOptionsScreen(m_pState));
        break;
    }
}

void AUnlocksScreen::OnDeactivate()
{
}

void AUnlocksScreen::OnActivate()
{
}

TBOOL AUnlocksScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

// The entries' callback: a_pData is one of the screen's m_aEntries.
void MainMenuEntryCallback(void *a_pData)
{
    AMainMenuScreen::Entry *pEntry = static_cast<AMainMenuScreen::Entry *>(a_pData);
    pEntry->m_pScreen->m_iStep = pEntry->m_iIndex + 1;
}
