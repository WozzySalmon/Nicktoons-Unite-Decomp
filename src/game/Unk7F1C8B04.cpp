// Unit 0x7F1C8B04-0x7F1C9628: TUnk7F1C8B04 (include/game/TUnk7F1C84DC.h),
// the in-game menu's message screen.

#include <new>
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F1C84DC.h"
#include "toshi/TSkeleton.h"
#include "game/AApplication.h"
#include "game/AGUISystem.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk801956A0.h"
#include "game/TUnk801956B4.h"
#include "game/TUnk80195710.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk7F038DD8.h"
#include "game/TUnk7F21A4EC.h"
#include "game/ACamera.h"
#include "game/AControllerRemovedState.h"
#include "toshi/TInputGCDeviceController.h"

extern const TCHAR *lbl_800A5004[] __asm__("lbl_800A5004");

TUnk7F1C8B04::TUnk7F1C8B04(AInGameMainMenuState *a_pState, TUnkCommand a_oCommand)
    : TUnk7F1CAEC0(a_pState, 0), m_oCommand(a_oCommand), m_pText(TNULL), m_pGlow(TNULL), m_pBox(TNULL),
      m_pBackground(TNULL)
{
}

TUnk7F1C8B04::~TUnk7F1C8B04() {}

void TUnk7F1C8B04::Open()
{
    TUINT32 uiBoxColour = 0xFFFFFF00;
    TUINT32 uiBackgroundColour = 0xFF;
    TFLOAT fWidth, fHeight;
    AGUISystem::ms_pSingleton->m_pRootElement->GetDimensions(fWidth, fHeight);
    TFLOAT fScreenWidth, fScreenHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fScreenWidth, fScreenHeight);
    TUnk801956C0 *pFont = TUnk801956C0::ms_pSingleton;
    m_pText = new TUnk7F038DD8();
    m_pText->SetUpText(pFont, m_wszText, pFont->GetWidth(m_wszText, 1.0f));
    m_pText->GetText()->SetLayoutWidth(fWidth * 0.7f);
    m_pText->m_iUnk30 = m_pText->m_iUnk2C = 4;
    m_pText->GetText()->m_iUnk3C = -1;
    m_pText->SetEnabled(1);
    m_pText->m_uiFlags |= 1;
    TFLOAT fTextWidth, fTextHeight;
    m_pText->GetText()->GetDimensions(fTextWidth, fTextHeight);
    m_pBox = new TUnk7F038C88();
    m_pBox->SetSize(fWidth * 0.85f, fTextHeight + 28.0f);
    m_pBox->m_iUnk30 = m_pBox->m_iUnk2C = 4;
    m_pBox->m_iUnk94 = uiBoxColour;
    m_pBox->SetEnabled(1);
    m_pBox->m_uiFlags |= 1;
    m_pGlow = new TUnk7F21A4EC(-1, 0xFF, 1, 1, lbl_800A5004);
    m_pBackground = new TUnk7F038C88();
    m_pBackground->SetSize(fScreenWidth, fScreenHeight);
    m_pBackground->m_iUnk30 = m_pBackground->m_iUnk2C = 4;
    m_pBackground->m_iUnk94 = uiBackgroundColour;
    m_pBackground->SetEnabled(1);
    m_pBackground->m_uiFlags |= 1;
    SetMenuMusic(1);
    SetMenuPaused(1);
    OnActivate();
}

void TUnk7F1C8B04::Close()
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

TBOOL TUnk7F1C8B04::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return TFALSE;
}

void TUnk7F1C8B04::Update(TFLOAT a_fDeltaTime)
{
}

void TUnk7F1C8B04::OnActivate()
{
    g_oTheApp.SetUnk78(1);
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

void TUnk7F1C8B04::OnDeactivate()
{
    m_pGlow->RemoveFromParent();
    m_pBox->RemoveFromParent();
    m_pText->RemoveFromParent();
    m_pBackground->RemoveFromParent();
}

void TUnk7F1C8B04::ClosePauseCallback(TUnk7F1C8B04 **a_ppScreen)
{
    TUnk7F1C8B04 *pScreen = *a_ppScreen;
    pScreen->SetMenuMusic(0);
    pScreen->SetMenuPaused(0);
    TUnk80195710::ms_pSingleton->Unk7F03A5C8();
    TUnk801956B4::ms_pSingleton->ClearLost();
    TUnk801956B4::ms_pSingleton->JoinAllDevices(0);
    pScreen->m_pState->RequestClose();
    pScreen->SwitchTo(TNULL);
    g_oTheApp.SetUnk78(0);
}

TBOOL TUnk7F1C8B04::OnDeviceInserted(void *a_pUnk)
{
    TInputDevice *pDevice = static_cast<TInputDevice *>(a_pUnk);
    TUnkCommand oCommand = MakeNoDeviceCommand(pDevice);
    TBOOL bClose;
    if (TUnk801956B4::ms_pSingleton->m_iUnkEC == 0)
        bClose = RejoinDevice(TUnk801956A0::ms_pSingleton->GetCommandFor(pDevice)) == TTRUE;
    else
        bClose = TTRUE;
    if (pDevice->IsA(&TInputGCDeviceController::ms_oClass) == TTRUE && bClose == TTRUE) {
        ClosePauseCallback(&m_pSelf);
        return TTRUE;
    }
    if (oCommand.m_pUnk0C != TNULL || oCommand.m_iCommand != 6) {
        return TTRUE;
    }
    TUnk7F1C9628 *pScreen = new TUnk7F1C9628(m_pState, oCommand);
    pScreen->SetDevice(m_pDevice);
    SwitchTo(pScreen);
    return TTRUE;
}

TBOOL TUnk7F1C8B04::OnDeviceRemoved(void *a_pUnk)
{
    TInputDevice *pDevice = static_cast<TInputDevice *>(a_pUnk);
    TUnk801956B4 *pManager = TUnk801956B4::ms_pSingleton;
    TUnkCommand oCommand = MakeCommand(pDevice);
    if (pManager->m_iUnkEC == 0 || TUnk801956B4::ms_pSingleton->m_iUnkEC == 1) {
        if (pManager->HasJoined(TUnk801956A0::ms_pSingleton->GetCommandFor(pDevice))) {
            if (pDevice->IsA(&TInputDeviceController::ms_oClass) == TTRUE) {
                if (TUnk80195D14::IsSingletonCreated() == TTRUE)
                    pManager->AddLost(oCommand, TUnk80195D14::ms_pSingleton->GetPlayerIndex(pDevice));
                else
                    pManager->AddLost(oCommand, 5);
                if (TUnk801956A0::ms_pSingleton->m_iUnk48 == 0) {
                    TUnk7F1C9628 *pScreen = new TUnk7F1C9628(m_pState, oCommand);
                    pScreen->SetDevice(m_pDevice);
                    SwitchTo(pScreen);
                }
            }
        }
    }
    return TTRUE;
}

TBOOL TUnk7F1C8B04::RejoinDevice(TUnkCommand a_oCommand)
{
    TUnk801956B4 *pManager = TUnk801956B4::ms_pSingleton;
    if (pManager->m_iUnkEC != 0)
        return TFALSE;
    TINT iPlayer = 5;
    pManager->TakeLost(a_oCommand, &iPlayer);
    if (TUnk80195D14::IsSingletonCreated() == TTRUE)
        TUnk80195D14::ms_pSingleton->SetController(iPlayer, TUnk801956A0::ms_pSingleton->FindDevice(a_oCommand.m_iUnk04, a_oCommand.m_iUnk00));
    TUnkCommand oNext;
    ClearCommand(&oNext);
    if (pManager->m_oUnk04.IsEmpty() == TTRUE)
        return TTRUE;
    oNext = pManager->m_oUnk04.Back().GetCommand();
    TUnk7F1C9628 *pScreen = new TUnk7F1C9628(m_pState, oNext);
    pScreen->SetDevice(m_pDevice);
    SwitchTo(pScreen);
    return TFALSE;
}
