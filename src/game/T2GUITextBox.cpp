// Unit 0x7F2AE940-0x7F2AEBC4: T2GUITextBox (include/game/T2GUITextBox.h), the
// text of the GUI.

#include <new>
#include "game/T2GUITextBox.h"
#include "game/T2GUIRenderer.h"
#include "toshi/TVector2.h"
#include "toshi/T2GUITransform.h"

// The font code (in game/T2GUIFont.cpp): the height of the text in the
// width, and the drawing of it.
TFLOAT Unk7F2AD2C0(void *a_pFont, void *a_pText, TFLOAT a_fWidth, TFLOAT a_fScale) __asm__("GetTextHeightWrapped__9T2GUIFontPCUsff");
void Unk7F2AD4A8(void *a_pFont, void *a_pText, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight,
                 TINT a_iColour, TFLOAT a_fScale, TINT a_iUnk58, void *a_pUnk) __asm__("DrawTextWrapped__9T2GUIFontPCUsffffifiPFiPfPf_v");

T2GUITextBox::T2GUITextBox() : m_pUnk4C(TNULL), m_iUnk50(0), m_fUnk54(1.0f), m_iUnk58(1), m_iUnk60(0)
{
}

T2GUITextBox::~T2GUITextBox()
{
}

void T2GUITextBox::SetFont(void *a_pFont, TFLOAT a_fWidth)
{
    m_iUnk50 = (TINT)a_pFont;
    m_fUnk34 = a_fWidth;
    m_iUnk5C = 1;
    m_iUnk60 = 0;
}

void T2GUITextBox::SetFixedSize(TINT a_iFixed, TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_iUnk60 = a_iFixed;
    if (a_iFixed != 0) {
        m_fUnk34 = a_fWidth;
        m_fUnk38 = a_fHeight;
        m_iUnk5C = 0;
    } else {
        m_fUnk34 = a_fWidth;
        m_iUnk5C = 1;
    }
}

void T2GUITextBox::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    if (m_iUnk60 == 0 && m_iUnk5C) {
        if (m_pUnk4C && m_iUnk50) {
            m_fUnk38 = Unk7F2AD2C0((void *)m_iUnk50, m_pUnk4C, m_fUnk34, m_fUnk54);
        } else {
            m_fUnk34 = 0.0f;
            m_fUnk38 = 0.0f;
        }
        m_iUnk5C = 0;
    }
    a_rfWidth = m_fUnk34;
    a_rfHeight = m_fUnk38;
}

void T2GUITextBox::RenderWithCallback(void *a_pUnk)
{
    if (m_iUnk50 && m_pUnk4C) {
        TVector2 vecPos;
        m_oTransform.GetTranslation(vecPos);
        TFLOAT fWidth;
        TFLOAT fHeight;
        GetDimensions(fWidth, fHeight);
        vecPos.x -= fWidth * 0.5f;
        vecPos.y -= fHeight * 0.5f;
        Unk7F2AD4A8((void *)m_iUnk50, m_pUnk4C, vecPos.x, vecPos.y, fWidth, fHeight, m_iUnk3C, m_fUnk54, m_iUnk58, a_pUnk);
    }
}

void T2GUITextBox::Render()
{
    RenderWithCallback(TNULL);
    T2GUIElement::Render();
}

void T2GUITextBox::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
}
