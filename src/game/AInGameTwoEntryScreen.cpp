// Unit 0x7F1C84DC-0x7F1C86F0: AInGameTwoEntryScreen (include/game/AInGameTwoEntryScreen.h),
// the first of the in-game menu's screens before AInGameMainMenuState.

#include <new>
#include "toshi/TRenderName.h"
#include "game/AGUIMenu.h"
#include "game/AInGameTwoEntryScreen.h"
#include "game/AApplication.h"
#include "game/AFonts.h"
#include "toshi/T2Locale.h"
#include "game/ALocaleString.h"

AInGameTwoEntryScreen::~AInGameTwoEntryScreen() {}

void AInGameTwoEntryScreen::Open()
{
    T2GUIFont *pFont = g_pLargeFont;
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_ALL_PLAYERS_DEAD_TITLE), TNULL, &m_pSelf, pFont, -1.0f, -1.0f);
    m_pMenu->SetEntryColour(0, -1, 1);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_EXIT), (void (*)(void *))ResumeCallback, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);
    SetMenuMusic(1);
    SetMenuPaused(1);
    m_iHintText = 3;
    AInGameMenuScreen::Open();
}

void AInGameTwoEntryScreen::Close()
{
}

TBOOL AInGameTwoEntryScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

void AInGameTwoEntryScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iChoice = 0;
    if (m_iChoice == 0) {
        m_pState->RequestQuit();
        SwitchTo(TNULL);
        g_oTheApp.SetPaused(0);
    }
}

void AInGameTwoEntryScreen::OnActivate()
{
    g_oTheApp.SetPaused(1);
}

void AInGameTwoEntryScreen::OnDeactivate()
{
}

void AInGameTwoEntryScreen::ResumeCallback(AInGameTwoEntryScreen **a_ppScreen)
{
    (*a_ppScreen)->m_iChoice = 0;
}
