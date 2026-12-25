// Unit 0x7F1C86F0-0x7F1C8B04: ADropOutScreen (include/game/AInGameTwoEntryScreen.h), a
// screen of the in-game menu.

#include <new>
#include "toshi/TRenderName.h"
#include "game/AGUIMenu.h"
#include "game/AInGameTwoEntryScreen.h"
#include "game/AInGameOptionsScreen.h"
#include "game/AApplication.h"
#include "game/AFloatHudElement.h"
#include "game/AMusicManager.h"
#include "game/APlayerManager.h"
#include "toshi/PPropertyReader.h"
#include "toshi/T2Locale.h"
#include "toshi/TInputGCDeviceController.h"

// The player's name (game/AInGameHud.cpp).
const TWCHAR *GetPlayerName(TINT a_iPlayer) __asm__("GetPlayerName__Fi");

ADropOutScreen::ADropOutScreen(AInGameMainMenuState *a_pState) : AInGameMenuScreen(a_pState, 3)
{
    m_iUnk08 = 2;
    m_pSelf = this;
}

ADropOutScreen::~ADropOutScreen() {}

void ADropOutScreen::Open()
{
    TINT iPlayer = 4;
    if (m_pDevice != TNULL && m_pDevice->IsA(&TInputDeviceController::ms_oClass))
        iPlayer = APlayerManager::ms_pSingleton->GetCharacterOfController((TINT)m_pDevice);
    TINT iColour = -1;
    if (iPlayer == 4) {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x154), TNULL, &m_pSelf, TNULL, -1.0f, -1.0f);
    } else {
        FormatTagsValue(m_wszTitle, 0x40, 0x155, PPropertyValue((TWCHAR *)GetPlayerName(iPlayer), TFALSE));
        iColour = APlayerManager::ms_pSingleton->GetColour(iPlayer);
        m_pMenu->AddTextEntry(m_wszTitle, TNULL, TNULL, TNULL, -1.0f, -1.0f);
    }
    m_pMenu->SetEntryColour(0, iColour, 1);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x156), (void (*)(void *))QuitNoCallback, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x157), (void (*)(void *))QuitYesCallback, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->LayOut(2, 0.0f, 0.0f, -1.0f, 50.0f);
    AInGameMenuScreen::Open();
}

void ADropOutScreen::Close()
{
}

TBOOL ADropOutScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TInputDevice *pSource = a_pEvent->m_pSource;
    if (m_pDevice == pSource)
        return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
    return TFALSE;
}

void ADropOutScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iUnk08 = 1;
    switch (m_iUnk08) {
    case 0:
        if (APlayerManager::ms_pSingleton->GetNumControlled() > 1) {
            APlayerManager::ms_pSingleton->OnDeviceRemoved((TInputDeviceController *)m_pDevice);
            SetMenuMusic(0);
            SetMenuPaused(0);
            AMusicManager::ms_pSingleton->CheckPlaying();
            m_pState->RequestClose();
            SwitchTo(TNULL);
            g_oTheApp.SetUnk78(0);
        } else {
            m_pState->RequestQuit();
            SwitchTo(TNULL);
            g_oTheApp.SetUnk78(0);
            g_oTheApp.SetUnk74(0);
        }
        break;
    case 1: {
        AInGamePauseScreen *pNext = new AInGamePauseScreen(m_pState);
        pNext->SetDevice(m_pDevice);
        SwitchTo(pNext);
        break;
    }
    }
}

void ADropOutScreen::OnActivate()
{
}

void ADropOutScreen::OnDeactivate()
{
}

void ADropOutScreen::QuitNoCallback(ADropOutScreen **a_ppScreen)
{
    (*a_ppScreen)->m_iUnk08 = 0;
}

void ADropOutScreen::QuitYesCallback(ADropOutScreen **a_ppScreen)
{
    (*a_ppScreen)->m_iUnk08 = 1;
}
