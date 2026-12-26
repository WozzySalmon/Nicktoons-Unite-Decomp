// Unit 0x7F1CDE44-0x7F1CE4A4: the menu screen AInGamePauseScreen.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TPString8.h"
#include "game/AGUIMenu.h"
#include "game/AInGameMenuScreen.h"
#include "game/AInGameOptionsScreen.h"
#include "game/AInGameMessageScreen.h"
#include "game/APlasmaBackground.h"
#include "game/AWeaponUpgradeList.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/AMusicManager.h"
#include "game/AInGameTwoEntryScreen.h"
#include "game/AInGameMainMenuState.h"
#include "game/ANickToonsWorldState.h"
#include "game/ALivesManager.h"
#include "game/AGUIFadingText.h"
#include "game/AHudPlayerIconRow.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/APlayerManager.h"
#include "game/AGUISystem.h"
#include "game/AHudData.h"
#include "game/ACheatManager.h"
#include "toshi/TMath.h"
#include "game/AGoddardSaveState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AInputMapManager.h"
#include "game/ASSeqState.h"
#include "game/T2GUITextureSection.h"
#include "game/AFonts.h"
#include "game/AInputDeviceManager.h"
#include "game/AVibratorManager.h"
#include "game/AControllerRemovedState.h"
#include "game/ALocaleString.h"

// --- AInGamePauseScreen ---

AInGamePauseScreen::AInGamePauseScreen(AInGameMainMenuState *a_pState)
    : AInGameMenuScreen(a_pState, 5), m_pPlayerIcons(TNULL)
{
    m_iChoice = 3;
    m_pSelf = this;
}

AInGamePauseScreen::~AInGamePauseScreen()
{
    T2GUIElement *pElement = m_pPlayerIcons;
    if (pElement) {
        pElement->RemoveFromParent();
        delete m_pPlayerIcons;
        m_pPlayerIcons = TNULL;
    }
}

void AInGamePauseScreen::Open()
{
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_PAUSE_MENU_TITLE));
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_RESUME), (void (*)(void *))OnEntry0, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_OPTIONS_TITLE), (void (*)(void *))OnEntry1, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_LEAVE_GAME), (void (*)(void *))OnEntry2, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->AddTextEntry(m_wszName, TNULL, &m_pSelf, g_pMenuFont, 0.0f, -1.0f);
    m_pMenu->AddTextEntry(m_wszTitleText, TNULL, &m_pSelf, g_pMenuFont, 0.0f, -1.0f);
    m_pMenu->SetEntryColour(3, -1, 1);
    m_pMenu->SetEntryColour(4, -1, 1);
    AHudPlayerIconData *pLayout = AHudData::ms_pSingleton->m_pPlayerIcons;
    m_pMenu->LayOut(-1, pLayout->m_fPauseMenuMargin, pLayout->m_fPauseMenuExtraHeight, pLayout->m_fPauseMenuWidth, 50.0f);

    m_pPlayerIcons = new AHudPlayerIconRow(AHudData::ms_pSingleton->m_pPlayerIcons->m_fSpacing);
    m_pPlayerIcons->m_iPivot = m_pPlayerIcons->m_iAnchor = 4;
    m_pMenu->m_pHighlightBar->AddChildTail(m_pPlayerIcons);
    TFLOAT fWidth, fHeight;
    m_pMenu->m_pHighlightBar->GetDimensions(fWidth, fHeight);
    m_pPlayerIcons->SetTransform(0.0f, fHeight * AHudData::ms_pSingleton->m_pPlayerIcons->m_fIconRowY, 0.0f);

    SetMenuMusic(1);
    SetMenuPaused(1);
    ACheatManager::ms_pSingleton->SetEnabled(1, 1);
    AInGameMenuScreen::Open();
}

void AInGamePauseScreen::Close()
{
    ACheatManager::ms_pSingleton->SetEnabled(0, 1);
}

void AInGamePauseScreen::OnInputEvent(const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(0x1000D) == TTRUE || a_pEvent->m_pSource->IsDown(0x2002D)) {
        if (a_pEvent->m_eEventType == 0)
            ACheatManager::ms_pSingleton->OnButton(*a_pEvent);
    }
}

TBOOL AInGamePauseScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(0x1000D) == TTRUE || a_pEvent->m_pSource->IsDown(0x2002D))
        return TTRUE;
    TInputDevice *pSource = a_pEvent->m_pSource;
    if (m_pDevice == pSource) {
        if (a_iCommand == 7)
            m_iChoice = 0;
        return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
    }
    return TFALSE;
}

void AInGamePauseScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iChoice = 0;

    switch (m_iChoice) {
    case 0:
        SetMenuMusic(0);
        SetMenuPaused(0);
        AMusicManager::ms_pSingleton->CheckPlaying();
        m_pState->RequestClose();
        SwitchTo(TNULL);
        g_oTheApp.SetPaused(0);
        break;
    case 1: {
        AInGameOptionsScreen *pScreen = new AInGameOptionsScreen(m_pState, 1);
        pScreen->SetDevice(m_pDevice);
        SwitchTo(pScreen);
        break;
    }
    case 2: {
        ADropOutScreen *pScreen = new ADropOutScreen(m_pState);
        pScreen->SetDevice(m_pDevice);
        SwitchTo(pScreen);
        break;
    }
    }
}

void AInGamePauseScreen::OnActivate()
{
    g_oTheApp.SetPaused(1);
}

void AInGamePauseScreen::OnDeactivate()
{
}

void AInGamePauseScreen::OnEntry0(AInGameOptionsEntry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iChoice = 0;
}

void AInGamePauseScreen::OnEntry1(AInGameOptionsEntry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iChoice = 1;
}

void AInGamePauseScreen::OnEntry2(AInGameOptionsEntry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iChoice = 2;
}

TFLOAT AInGamePauseScreen::UnkStripped(TFLOAT a_fValue)
{
    return a_fValue == 1.0f ? 0.0f : a_fValue;
}
