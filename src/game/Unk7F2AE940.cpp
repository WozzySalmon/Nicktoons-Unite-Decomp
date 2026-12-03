// Unit 0x7F2AE940-0x7F2AEBC4: TUnk7F2AE940 (include/game/TUnk7F2AE940.h), the
// text of the GUI.

#include <new>
#include "game/TUnk7F2AE940.h"
#include "game/TUnk7F2AE894.h"
#include "toshi/TVector2.h"
#include "toshi/T2GUITransform.h"

// The font code (in game/Unk7F2ABEBC.cpp): the height of the text in the
// width, and the drawing of it.
TFLOAT Unk7F2AD2C0(void *a_pFont, void *a_pText, TFLOAT a_fWidth, TFLOAT a_fScale) __asm__("fn_7F2AD2C0");
void Unk7F2AD4A8(void *a_pFont, void *a_pText, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight,
                 TINT a_iColour, TFLOAT a_fScale, TINT a_iUnk58, void *a_pUnk) __asm__("fn_7F2AD4A8");

TUnk7F2AE940::TUnk7F2AE940() : m_pUnk4C(TNULL), m_iUnk50(0), m_fUnk54(1.0f), m_iUnk58(1), m_iUnk60(0)
{
}

TUnk7F2AE940::~TUnk7F2AE940()
{
}

void TUnk7F2AE940::SetFont(void *a_pFont, TFLOAT a_fWidth)
{
    m_iUnk50 = (TINT)a_pFont;
    m_fUnk34 = a_fWidth;
    m_iUnk5C = 1;
    m_iUnk60 = 0;
}

void TUnk7F2AE940::SetFixedSize(TINT a_iFixed, TFLOAT a_fWidth, TFLOAT a_fHeight)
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

void TUnk7F2AE940::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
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

void TUnk7F2AE940::Unk7F2AEAB8(void *a_pUnk)
{
    if (m_iUnk50 && m_pUnk4C) {
        T2GUITransform *pTransform = (T2GUITransform *)&m_fUnk0C;
        TVector2 vecPos;
        vecPos.y = pTransform->m_aVectors[2].y;
        vecPos.x = pTransform->m_aVectors[2].x;
        TFLOAT fWidth;
        TFLOAT fHeight;
        GetDimensions(fWidth, fHeight);
        vecPos.x -= fWidth * 0.5f;
        vecPos.y -= fHeight * 0.5f;
        Unk7F2AD4A8((void *)m_iUnk50, m_pUnk4C, vecPos.x, vecPos.y, fWidth, fHeight, m_iUnk3C, m_fUnk54, m_iUnk58, a_pUnk);
    }
}

void TUnk7F2AE940::Render()
{
    Unk7F2AEAB8(TNULL);
    TUnkGUIElement::Render();
}

void TUnk7F2AE940::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
}
