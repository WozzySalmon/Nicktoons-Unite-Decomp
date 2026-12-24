// Unit 0x7F038DD8-0x7F038FAC: TUnk7F038DD8.
#include <new>
#include "game/TUnk7F038DD8.h"
#include "game/T2GUIFont.h"

// ---- TUnk7F038DD8: a menu text ----

TUnk7F038DD8::TUnk7F038DD8() : m_pFont(TNULL)
{
}

TUnk7F038DD8::~TUnk7F038DD8()
{
}

void TUnk7F038DD8::SetUpText(void *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth)
{
    m_pFont = a_pFont;
    T2GUITextBox *pText = &m_oText;
    pText->SetFont(m_pFont, a_fWidth);
    pText->SetText(a_wszText);
}

void TUnk7F038DD8::Highlight()
{
    T2GUITextBox *pText = &m_oText;
    pText->SetScale(1.1f);
    pText->SetColour(0xFFFF8080);
}

void TUnk7F038DD8::Unhighlight()
{
    T2GUITextBox *pText = &m_oText;
    pText->SetScale(1.0f);
    pText->SetColour(0xFFFFFFFF);
}

void TUnk7F038DD8::Render()
{
    m_oText.RenderWithCallback(TNULL);
    T2GUIElement::Render();
}

TFLOAT TUnk7F038DD8::Unk17()
{
    return ((T2GUIFont *)m_pFont)->GetLinesMargin();
}

TFLOAT TUnk7F038DD8::Unk18()
{
    return ((T2GUIFont *)m_pFont)->GetLinesMargin();
}

void TUnk7F038DD8::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.GetDimensions(a_rfWidth, a_rfHeight);
}
