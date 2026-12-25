// Unit 0x7F038DD8-0x7F038FAC: AGUIText.
#include <new>
#include "game/AGUIText.h"
#include "game/T2GUIFont.h"

// ---- AGUIText: a menu text ----

AGUIText::AGUIText() : m_pFont(TNULL)
{
}

AGUIText::~AGUIText()
{
}

void AGUIText::SetUpText(void *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth)
{
    m_pFont = a_pFont;
    T2GUITextBox *pText = &m_oText;
    pText->SetFont(m_pFont, a_fWidth);
    pText->SetText(a_wszText);
}

void AGUIText::Highlight()
{
    T2GUITextBox *pText = &m_oText;
    pText->SetScale(1.1f);
    pText->SetColour(0xFFFF8080);
}

void AGUIText::Unhighlight()
{
    T2GUITextBox *pText = &m_oText;
    pText->SetScale(1.0f);
    pText->SetColour(0xFFFFFFFF);
}

void AGUIText::Render()
{
    m_oText.RenderWithCallback(TNULL);
    T2GUIElement::Render();
}

TFLOAT AGUIText::GetMarginTop()
{
    return ((T2GUIFont *)m_pFont)->GetLinesMargin();
}

TFLOAT AGUIText::GetMarginBottom()
{
    return ((T2GUIFont *)m_pFont)->GetLinesMargin();
}

void AGUIText::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.GetDimensions(a_rfWidth, a_rfHeight);
}
