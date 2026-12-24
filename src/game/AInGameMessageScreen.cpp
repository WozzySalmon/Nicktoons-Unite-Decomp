// Unit 0x7F1CEA3C-0x7F1CEFE4: the start-up screen AInGameMessageScreen.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AInGameMessageScreen.h"
#include "game/AInputMapManager.h"

AInGameMessageScreen::AInGameMessageScreen(AInGameMainMenuState *a_pState)
    : AInGameMenuScreen(a_pState, 0)
{
    m_iUnk120 = -1;
    m_fUnk130 = 0.0f;
    m_pBackdrop = TNULL;
    m_iUnk128 = 0;
    m_pUnk12C = TNULL;
    m_iUnk134 = 0;
    CreateBackground();
    CreateTextBox();
}

AInGameMessageScreen::~AInGameMessageScreen()
{
    OnDeactivate();
    m_pUnk12C->RemoveFromParent();
    m_pBackdrop->RemoveFromParent();
    delete m_pUnk12C;
    m_pUnk12C = TNULL;
    delete m_pBackdrop;
    m_pBackdrop = TNULL;
}

void AInGameMessageScreen::CreateBackground()
{
    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);
    m_pBackdrop = new T2GUIRectangle();
    m_pBackdrop->Create(fWidth, fHeight);
    m_pBackdrop->m_iUnk30 = m_pBackdrop->m_iUnk2C = 4;
    m_pBackdrop->m_iUnk3C = 0x3F;
    m_pBackdrop->m_uiFlags |= 1;
    AGUISystemView::ms_pSingleton->GetRootElement()->AddChildTail(m_pBackdrop);
}

void AInGameMessageScreen::CreateTextBox()
{
    m_pUnk12C = new AGUIMessagePrompt();
    m_pUnk12C->m_iUnk30 = m_pUnk12C->m_iUnk2C = 4;
    m_pUnk12C->m_uiFlags |= 1;
    m_pBackdrop->AddChildTail(m_pUnk12C);
}

void AInGameMessageScreen::OnActivate()
{
    if (m_iUnk128 != 0) {
        ShowBox(1);
        m_pBackdrop->m_uiFlags |= 1;
    }
    if (g_oTheApp.m_unk78 == 0)
        g_oTheApp.SetUnk78(1);
}

void AInGameMessageScreen::OnDeactivate()
{
    ShowBox(0);
    g_oTheApp.SetUnk78(0);
}

TBOOL AInGameMessageScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_iCommand == 1 && m_iUnk134 == 1) {
        m_iUnk128 = 0;
        m_pState->RequestClose();
        SwitchTo(TNULL);
    }
    return TTRUE;
}

void AInGameMessageScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk134 == 0) {
        m_fUnk130 += a_fDeltaTime;
        if (m_fUnk130 > 1.0f) {
            m_iUnk134 = 1;
            m_pUnk12C->SetPromptEnabled(1);
        }
    }
}

void AInGameMessageScreen::ShowMessage(const TWCHAR *a_wszText)
{
    AInputMap *pMap = AInputMapManager::ms_pSingleton->FindMap(
        TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    AInputMapManager::ms_pSingleton->PushInputMap(pMap);
    if (m_pUnk12C) {
        m_fUnk130 = 0.0f;
        m_iUnk134 = 0;
        m_pUnk12C->SetMessage(a_wszText, TTRUE);
        m_pUnk12C->SetFlag(1, TTRUE);
        m_pUnk12C->SetPromptEnabled(0);
        m_iUnk128 = TTRUE;
        TUnk8019565C30 *pColours = AHudData::ms_pSingleton->m_pMessageBox;
        TUINT32 uiColour;
        if (m_iUnk120 == 0)
            uiColour = (TINT)(pColours->m_fUnk48 * 255.0f) << 24 | (TINT)(pColours->m_fUnk4C * 255.0f) << 16 |
                       (TINT)(pColours->m_fUnk50 * 255.0f) << 8 | 0xFF;
        else
            uiColour = (TINT)(pColours->m_fUnk3C * 255.0f) << 24 | (TINT)(pColours->m_fUnk40 * 255.0f) << 16 |
                       (TINT)(pColours->m_fUnk44 * 255.0f) << 8 | 0xFF;
        m_pUnk12C->SetColourB(uiColour);
    }
    AInputMapManager::ms_pSingleton->PopInputMap();
}

void AInGameMessageScreen::ShowBox(TINT a_bShow)
{
    if (m_pUnk12C)
        m_pUnk12C->SetFlag(1, a_bShow == 1);
    if (m_pBackdrop)
        m_pBackdrop->SetFlag(1, a_bShow == 1);
}

void AInGameMessageScreen::Open()
{
}

void AInGameMessageScreen::Close()
{
}
