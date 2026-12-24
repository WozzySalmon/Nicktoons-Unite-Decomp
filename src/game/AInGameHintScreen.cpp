// Unit 0x7F1CE4A4-0x7F1CE810: the start-up screen AInGameHintScreen.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AInGameMessageScreen.h"
#include "game/T2GUIRectangle.h"
#include "game/AMenuFont.h"

extern TCHAR g_apszFrameStyle[];


AInGameHintScreen::AInGameHintScreen(AInGameMainMenuState *a_pState)
    : AInGameMessageScreen(a_pState)
{
    m_pHintText = TNULL;
    m_pFrame = TNULL;
    m_pHolder = TNULL;
    m_iUnk120 = 0;
    AGUIFramedText *pBack = new AGUIFramedText();
    m_pHintText = pBack;
    pBack->m_iPivot = pBack->m_iAnchor = 4;
    m_pPrompt->AddChildTail(m_pHintText);
    m_pFrame = new AGUIFrame(-1, 0xFF, 1, 0, (const TCHAR **)g_apszFrameStyle);
    m_pFrame->m_fBorderScale = 0.1f;
    m_pHolder = new T2GUIRectangle();
    m_pHolder->m_uiFlags |= 1;
    m_pHolder->m_iColour = 0;
    m_pHolder->SetAttachment(1, 7);
    m_pHolder->AddChildTail(m_pHintText);
    m_pPrompt->AddChildTail(m_pHolder);
}

AInGameHintScreen::~AInGameHintScreen()
{
    OnDeactivate();
    m_pHintText->RemoveFromParent();
    m_pHolder->RemoveFromParent();
    m_pFrame->RemoveFromParent();
    delete m_pHintText;
    m_pHintText = TNULL;
    delete m_pHolder;
    m_pHolder = TNULL;
    delete m_pFrame;
    m_pFrame = TNULL;
}

void AInGameHintScreen::ShowMessageWithHint(const TWCHAR *a_wszText, const TWCHAR *a_wszHint)
{
    if (m_pHintText && m_pFrame && m_pHolder && a_wszHint) {
        AMenuFont *pFont = AMenuFont::ms_pUnk801956CC;
        m_pHintText->SetText(pFont, pFont->GetWidth(a_wszHint, 1.0f), a_wszHint, 0.0f, 1.0f, 1.25f);
        TFLOAT fWidth, fHeight;
        m_pHintText->GetDimensions(fWidth, fHeight);
        m_pHintText->AddChildTail(m_pFrame);
        m_pHintText->m_iSelected = 1;
        m_pFrame->SetDimensions(fWidth * 1.25f, fHeight + fHeight);
        m_pFrame->GetDimensions(fWidth, fHeight);
        m_pHolder->Create(fWidth, fHeight);
    }
    ShowMessage(a_wszText);
}
