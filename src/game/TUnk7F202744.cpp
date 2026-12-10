// Unit 0x7F202744-0x7F2029D8: TUnk7F202744.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk801956C0.h"

// ---- TUnk7F202744: a line of the credits ----

TUnk7F202744::TUnk7F202744(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fUnk64 = a_fHeight * 0.5f;
    Unk7F2AE9D0(this, TNULL, a_fWidth);
    m_iUnk30 = m_iUnk2C = 7;
    m_uiFlags &= ~1;
}

void TUnk7F202744::SetText(const TWCHAR *a_wszText, TUnk801956C0 *a_pFont, TFLOAT a_fSpacing)
{
    m_iUnk50 = (TINT)a_pFont;
    m_pUnk4C = (void *)a_wszText;
    m_iUnk5C = 1;
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    TUnk801956C0 *pFont = TUnk801956C0::ms_pSingleton;
    SetDimensions(fWidth, Unk7F2AD1B8(pFont));
    m_fUnk68 = Unk7F2AD1B8(pFont) + a_fSpacing;
    Unk7F2AC944(0.0f, m_fUnk68, 0.0f);
    m_uiFlags |= 1;
}

TUnk7F202744::~TUnk7F202744()
{
    RemoveFromParent();
}

void TUnk7F202744::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible()) {
        m_fUnk68 -= a_fDeltaTime * 25.0f;
        if (!(-m_fUnk68 <= m_fUnk64))
            m_uiFlags &= ~1;
        Unk7F2AC944(0.0f, m_fUnk68, 0.0f);
        TUnkGUIElement::Tick(a_fDeltaTime);
    }
}

TBOOL TUnk7F202744::Unk7F2029B8()
{
    return m_fUnk68 <= 0.0f;
}
