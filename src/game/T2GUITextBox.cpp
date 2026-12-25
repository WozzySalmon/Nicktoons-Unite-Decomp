// Unit 0x7F2AE940-0x7F2AEBC4: T2GUITextBox (include/game/T2GUITextBox.h), the
// text of the GUI.

#include <new>
#include "game/T2GUITextBox.h"
#include "game/T2GUIRenderer.h"
#include "toshi/TVector2.h"
#include "toshi/T2GUITransform.h"

// The font code (in game/T2GUIFont.cpp): the height of the text in the
// width, and the drawing of it.
TFLOAT T2GUIFont_GetTextHeightWrapped(void *a_pFont, void *a_pText, TFLOAT a_fWidth, TFLOAT a_fScale) __asm__("GetTextHeightWrapped__9T2GUIFontPCUsff");
void T2GUIFont_DrawTextWrapped(void *a_pFont, void *a_pText, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight,
                 TINT a_iColour, TFLOAT a_fScale, TINT a_iUnk58, void *a_pUnk) __asm__("DrawTextWrapped__9T2GUIFontPCUsffffifiPFiPfPf_v");

T2GUITextBox::T2GUITextBox() : m_wszText(TNULL), m_iFont(0), m_fTextScale(1.0f), m_iAlignment(1), m_iFixedSize(0)
{
}

T2GUITextBox::~T2GUITextBox()
{
}

void T2GUITextBox::SetFont(void *a_pFont, TFLOAT a_fWidth)
{
    m_iFont = (TINT)a_pFont;
    m_fWidth = a_fWidth;
    m_iHeightDirty = 1;
    m_iFixedSize = 0;
}

void T2GUITextBox::SetFixedSize(TINT a_iFixed, TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_iFixedSize = a_iFixed;
    if (a_iFixed != 0) {
        m_fWidth = a_fWidth;
        m_fHeight = a_fHeight;
        m_iHeightDirty = 0;
    } else {
        m_fWidth = a_fWidth;
        m_iHeightDirty = 1;
    }
}

void T2GUITextBox::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    if (m_iFixedSize == 0 && m_iHeightDirty) {
        if (m_wszText && m_iFont) {
            m_fHeight = T2GUIFont_GetTextHeightWrapped((void *)m_iFont, m_wszText, m_fWidth, m_fTextScale);
        } else {
            m_fWidth = 0.0f;
            m_fHeight = 0.0f;
        }
        m_iHeightDirty = 0;
    }
    a_rfWidth = m_fWidth;
    a_rfHeight = m_fHeight;
}

void T2GUITextBox::RenderWithCallback(void *a_pUnk)
{
    if (m_iFont && m_wszText) {
        TVector2 vecPos;
        m_oTransform.GetTranslation(vecPos);
        TFLOAT fWidth;
        TFLOAT fHeight;
        GetDimensions(fWidth, fHeight);
        vecPos.x -= fWidth * 0.5f;
        vecPos.y -= fHeight * 0.5f;
        T2GUIFont_DrawTextWrapped((void *)m_iFont, m_wszText, vecPos.x, vecPos.y, fWidth, fHeight, m_iColour, m_fTextScale, m_iAlignment, a_pUnk);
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
