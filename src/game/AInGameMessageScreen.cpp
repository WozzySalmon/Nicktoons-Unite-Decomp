// Unit 0x7F1CEA3C-0x7F1CEFE4: the start-up screen AInGameMessageScreen.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AInGameMessageScreen.h"
#include "game/AInputMapManager.h"

AInGameMessageScreen::AInGameMessageScreen(AInGameMainMenuState *a_pState)
    : AInGameMenuScreen(a_pState, 0)
{
    m_iUnk120 = -1;
    m_fShownTime = 0.0f;
    m_pBackdrop = TNULL;
    m_iWaitingForInput = 0;
    m_pPrompt = TNULL;
    m_iPromptShown = 0;
    CreateBackground();
    CreateTextBox();
}

AInGameMessageScreen::~AInGameMessageScreen()
{
    OnDeactivate();
    m_pPrompt->RemoveFromParent();
    m_pBackdrop->RemoveFromParent();
    delete m_pPrompt;
    m_pPrompt = TNULL;
    delete m_pBackdrop;
    m_pBackdrop = TNULL;
}

void AInGameMessageScreen::CreateBackground()
{
    TFLOAT fWidth, fHeight;
    g_pT2GUI->m_pRootElement->GetDimensions(fWidth, fHeight);
    m_pBackdrop = new T2GUIRectangle();
    m_pBackdrop->Create(fWidth, fHeight);
    m_pBackdrop->m_iPivot = m_pBackdrop->m_iAnchor = 4;
    m_pBackdrop->m_iColour = 0x3F;
    m_pBackdrop->m_uiFlags |= 1;
    AGUISystemView::ms_pSingleton->GetRootElement()->AddChildTail(m_pBackdrop);
}

void AInGameMessageScreen::CreateTextBox()
{
    m_pPrompt = new AGUIMessagePrompt();
    m_pPrompt->m_iPivot = m_pPrompt->m_iAnchor = 4;
    m_pPrompt->m_uiFlags |= 1;
    m_pBackdrop->AddChildTail(m_pPrompt);
}

void AInGameMessageScreen::OnActivate()
{
    if (m_iWaitingForInput != 0) {
        ShowBox(1);
        m_pBackdrop->m_uiFlags |= 1;
    }
    if (g_oTheApp.m_iPaused == 0)
        g_oTheApp.SetUnk78(1);
}

void AInGameMessageScreen::OnDeactivate()
{
    ShowBox(0);
    g_oTheApp.SetUnk78(0);
}

TBOOL AInGameMessageScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_iCommand == 1 && m_iPromptShown == 1) {
        m_iWaitingForInput = 0;
        m_pState->RequestClose();
        SwitchTo(TNULL);
    }
    return TTRUE;
}

void AInGameMessageScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_iPromptShown == 0) {
        m_fShownTime += a_fDeltaTime;
        if (m_fShownTime > 1.0f) {
            m_iPromptShown = 1;
            m_pPrompt->SetPromptEnabled(1);
        }
    }
}

void AInGameMessageScreen::ShowMessage(const TWCHAR *a_wszText)
{
    AInputMap *pMap = AInputMapManager::ms_pSingleton->FindMap(
        TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    AInputMapManager::ms_pSingleton->PushInputMap(pMap);
    if (m_pPrompt) {
        m_fShownTime = 0.0f;
        m_iPromptShown = 0;
        m_pPrompt->SetMessage(a_wszText, TTRUE);
        m_pPrompt->SetFlag(1, TTRUE);
        m_pPrompt->SetPromptEnabled(0);
        m_iWaitingForInput = TTRUE;
        AHudMessageBoxData *pColours = AHudData::ms_pSingleton->m_pMessageBox;
        TUINT32 uiColour;
        if (m_iUnk120 == 0)
            uiColour = (TINT)(pColours->m_fBackRed3 * 255.0f) << 24 | (TINT)(pColours->m_fBackGreen3 * 255.0f) << 16 |
                       (TINT)(pColours->m_fBackBlue3 * 255.0f) << 8 | 0xFF;
        else
            uiColour = (TINT)(pColours->m_fBackRed2 * 255.0f) << 24 | (TINT)(pColours->m_fBackGreen2 * 255.0f) << 16 |
                       (TINT)(pColours->m_fBackBlue2 * 255.0f) << 8 | 0xFF;
        m_pPrompt->SetColourB(uiColour);
    }
    AInputMapManager::ms_pSingleton->PopInputMap();
}

void AInGameMessageScreen::ShowBox(TINT a_bShow)
{
    if (m_pPrompt)
        m_pPrompt->SetFlag(1, a_bShow == 1);
    if (m_pBackdrop)
        m_pBackdrop->SetFlag(1, a_bShow == 1);
}

void AInGameMessageScreen::Open()
{
}

void AInGameMessageScreen::Close()
{
}
