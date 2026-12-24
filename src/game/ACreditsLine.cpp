// Unit 0x7F202744-0x7F2029D8: ACreditsLine.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/TUnk801956C0.h"

// ---- ACreditsLine: a line of the credits ----

ACreditsLine::ACreditsLine(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fUnk64 = a_fHeight * 0.5f;
    Unk7F2AE9D0(this, TNULL, a_fWidth);
    m_iUnk30 = m_iUnk2C = 7;
    m_uiFlags &= ~1;
}

void ACreditsLine::SetText(const TWCHAR *a_wszText, TUnk801956C0 *a_pFont, TFLOAT a_fSpacing)
{
    m_iUnk50 = (TINT)a_pFont;
    m_pUnk4C = (void *)a_wszText;
    m_iUnk5C = 1;
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    TUnk801956C0 *pFont = TUnk801956C0::ms_pSingleton;
    SetDimensions(fWidth, Unk7F2AD1B8(pFont));
    m_fUnk68 = Unk7F2AD1B8(pFont) + a_fSpacing;
    SetTransform(0.0f, m_fUnk68, 0.0f);
    m_uiFlags |= 1;
}

ACreditsLine::~ACreditsLine()
{
    RemoveFromParent();
}

void ACreditsLine::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible()) {
        m_fUnk68 -= a_fDeltaTime * 25.0f;
        if (-m_fUnk68 > m_fUnk64)
            m_uiFlags &= ~1;
        SetTransform(0.0f, m_fUnk68, 0.0f);
        T2GUIElement::Tick(a_fDeltaTime);
    }
}

TBOOL ACreditsLine::IsNextLineDue()
{
    return m_fUnk68 <= 0.0f;
}
