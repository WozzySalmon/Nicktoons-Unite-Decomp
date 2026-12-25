// Unit 0x7F1C8B04-0x7F1C9628: AControllerMessageScreen (include/game/AInGameTwoEntryScreen.h),
// the in-game menu's message screen.

#include <new>
#include "game/AGUIMenu.h"
#include "game/AInGameTwoEntryScreen.h"
#include "toshi/TSkeleton.h"
#include "game/AApplication.h"
#include "game/AGUISystem.h"
#include "game/AFonts.h"
#include "game/AInputDeviceManager.h"
#include "game/AJoinManager.h"
#include "game/AMusicManager.h"
#include "game/APlayerManager.h"
#include "game/AGUIText.h"
#include "game/AGUIFrame.h"
#include "game/ACamera.h"
#include "game/AControllerRemovedState.h"
#include "toshi/TInputGCDeviceController.h"
#include "game/AGUIPicture.h"

extern const TCHAR *g_apszFrameStyle[];

AControllerMessageScreen::AControllerMessageScreen(AInGameMainMenuState *a_pState, ADeviceCommand a_oCommand)
    : AInGameMenuScreen(a_pState, 0), m_oCommand(a_oCommand), m_pText(TNULL), m_pGlow(TNULL), m_pBox(TNULL),
      m_pBackground(TNULL)
{
}

AControllerMessageScreen::~AControllerMessageScreen() {}

void AControllerMessageScreen::Open()
{
    TUINT32 uiBoxColour = 0xFFFFFF00;
    TUINT32 uiBackgroundColour = 0xFF;
    TFLOAT fWidth, fHeight;
    AGUISystem::ms_pSingleton->m_pRootElement->GetDimensions(fWidth, fHeight);
    TFLOAT fScreenWidth, fScreenHeight;
    g_pT2GUI->m_pRootElement->GetDimensions(fScreenWidth, fScreenHeight);
    T2GUIFont *pFont = g_pMenuFont;
    m_pText = new AGUIText();
    m_pText->SetUpText(pFont, m_wszText, pFont->GetTextWidth(m_wszText, 1.0f));
    m_pText->GetText()->SetLayoutWidth(fWidth * 0.7f);
    m_pText->m_iPivot = m_pText->m_iAnchor = 4;
    m_pText->GetText()->m_iColour = -1;
    m_pText->SetEnabled(1);
    m_pText->m_uiFlags |= 1;
    TFLOAT fTextWidth, fTextHeight;
    m_pText->GetText()->GetDimensions(fTextWidth, fTextHeight);
    m_pBox = new AGUIPicture();
    m_pBox->SetSize(fWidth * 0.85f, fTextHeight + 28.0f);
    m_pBox->m_iPivot = m_pBox->m_iAnchor = 4;
    m_pBox->m_oPicture.m_iColour = uiBoxColour;
    m_pBox->SetEnabled(1);
    m_pBox->m_uiFlags |= 1;
    m_pGlow = new AGUIFrame(-1, 0xFF, 1, 1, g_apszFrameStyle);
    m_pBackground = new AGUIPicture();
    m_pBackground->SetSize(fScreenWidth, fScreenHeight);
    m_pBackground->m_iPivot = m_pBackground->m_iAnchor = 4;
    m_pBackground->m_oPicture.m_iColour = uiBackgroundColour;
    m_pBackground->SetEnabled(1);
    m_pBackground->m_uiFlags |= 1;
    SetMenuMusic(1);
    SetMenuPaused(1);
    OnActivate();
}

void AControllerMessageScreen::Close()
{
    if (m_pGlow) {
        m_pGlow->RemoveFromParent();
        delete m_pGlow;
        m_pGlow = TNULL;
    }
    if (m_pBox) {
        m_pBox->RemoveFromParent();
        delete m_pBox;
        m_pBox = TNULL;
    }
    if (m_pText) {
        m_pText->RemoveFromParent();
        delete m_pText;
        m_pText = TNULL;
    }
    if (m_pBackground) {
        m_pBackground->RemoveFromParent();
        delete m_pBackground;
        m_pBackground = TNULL;
    }
}

TBOOL AControllerMessageScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return TFALSE;
}

void AControllerMessageScreen::Update(TFLOAT a_fDeltaTime)
{
}

void AControllerMessageScreen::OnActivate()
{
    g_oTheApp.SetPaused(1);
    m_pGlow->RemoveFromParent();
    m_pBox->RemoveFromParent();
    m_pText->RemoveFromParent();
    m_pBackground->RemoveFromParent();
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    pRoot->AddChildTail(m_pBackground);
    m_pBox->AddChildTail(m_pGlow);
    pRoot->AddChildTail(m_pBox);
    pRoot->AddChildTail(m_pText);
}

void AControllerMessageScreen::OnDeactivate()
{
    m_pGlow->RemoveFromParent();
    m_pBox->RemoveFromParent();
    m_pText->RemoveFromParent();
    m_pBackground->RemoveFromParent();
}

void AControllerMessageScreen::ClosePauseCallback(AControllerMessageScreen **a_ppScreen)
{
    AControllerMessageScreen *pScreen = *a_ppScreen;
    pScreen->SetMenuMusic(0);
    pScreen->SetMenuPaused(0);
    AMusicManager::ms_pSingleton->CheckPlaying();
    AJoinManager::ms_pSingleton->ClearLost();
    AJoinManager::ms_pSingleton->JoinAllDevices(0);
    pScreen->m_pState->RequestClose();
    pScreen->SwitchTo(TNULL);
    g_oTheApp.SetPaused(0);
}

TBOOL AControllerMessageScreen::OnDeviceInserted(void *a_pInputEvent)
{
    TInputDevice *pDevice = static_cast<TInputDevice *>(a_pInputEvent);
    ADeviceCommand oCommand = MakeNoDeviceCommand(pDevice);
    TBOOL bClose;
    if (AJoinManager::ms_pSingleton->m_iJoinMode == 0)
        bClose = RejoinDevice(AInputDeviceManager::ms_pSingleton->GetCommandFor(pDevice)) == TTRUE;
    else
        bClose = TTRUE;
    if (pDevice->IsA(&TInputGCDeviceController::ms_oClass) == TTRUE && bClose == TTRUE) {
        ClosePauseCallback(&m_pSelf);
        return TTRUE;
    }
    if (oCommand.m_pDevice != TNULL || oCommand.m_iCommand != 6) {
        return TTRUE;
    }
    AControllerLostScreen *pScreen = new AControllerLostScreen(m_pState, oCommand);
    pScreen->SetDevice(m_pDevice);
    SwitchTo(pScreen);
    return TTRUE;
}

TBOOL AControllerMessageScreen::OnDeviceRemoved(void *a_pDevice)
{
    TInputDevice *pDevice = static_cast<TInputDevice *>(a_pDevice);
    AJoinManager *pManager = AJoinManager::ms_pSingleton;
    ADeviceCommand oCommand = MakeCommand(pDevice);
    if (pManager->m_iJoinMode == 0 || AJoinManager::ms_pSingleton->m_iJoinMode == 1) {
        if (pManager->HasJoined(AInputDeviceManager::ms_pSingleton->GetCommandFor(pDevice))) {
            if (pDevice->IsA(&TInputDeviceController::ms_oClass) == TTRUE) {
                if (APlayerManager::IsSingletonCreated() == TTRUE)
                    pManager->AddLost(oCommand, APlayerManager::ms_pSingleton->GetPlayerIndex(pDevice));
                else
                    pManager->AddLost(oCommand, 5);
                if (AInputDeviceManager::ms_pSingleton->m_iUnk48 == 0) {
                    AControllerLostScreen *pScreen = new AControllerLostScreen(m_pState, oCommand);
                    pScreen->SetDevice(m_pDevice);
                    SwitchTo(pScreen);
                }
            }
        }
    }
    return TTRUE;
}

TBOOL AControllerMessageScreen::RejoinDevice(ADeviceCommand a_oCommand)
{
    AJoinManager *pManager = AJoinManager::ms_pSingleton;
    if (pManager->m_iJoinMode != 0)
        return TFALSE;
    TINT iPlayer = 5;
    pManager->TakeLost(a_oCommand, &iPlayer);
    if (APlayerManager::IsSingletonCreated() == TTRUE)
        APlayerManager::ms_pSingleton->SetController(iPlayer, AInputDeviceManager::ms_pSingleton->FindDevice(a_oCommand.m_iSubPort, a_oCommand.m_iPort));
    ADeviceCommand oNext;
    ClearCommand(&oNext);
    if (pManager->m_oLostDevices.IsEmpty() == TTRUE)
        return TTRUE;
    oNext = pManager->m_oLostDevices.Back().GetCommand();
    AControllerLostScreen *pScreen = new AControllerLostScreen(m_pState, oNext);
    pScreen->SetDevice(m_pDevice);
    SwitchTo(pScreen);
    return TFALSE;
}
