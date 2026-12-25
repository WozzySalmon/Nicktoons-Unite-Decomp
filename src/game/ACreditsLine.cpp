// Unit 0x7F202744-0x7F2029D8: ACreditsLine.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/AFonts.h"

// ---- ACreditsLine: a line of the credits ----

ACreditsLine::ACreditsLine(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fTopLimit = a_fHeight * 0.5f;
    SetFont(TNULL, a_fWidth);
    m_iPivot = m_iAnchor = 7;
    m_uiFlags &= ~1;
}

void ACreditsLine::SetText(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TFLOAT a_fSpacing)
{
    m_pFont = a_pFont;
    m_wszText = a_wszText;
    m_iHeightDirty = 1;
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    T2GUIFont *pFont = g_pMenuFont;
    SetDimensions(fWidth, pFont->GetLineHeight());
    m_fDistanceLeft = pFont->GetLineHeight() + a_fSpacing;
    SetTransform(0.0f, m_fDistanceLeft, 0.0f);
    m_uiFlags |= 1;
}

ACreditsLine::~ACreditsLine()
{
    RemoveFromParent();
}

void ACreditsLine::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible()) {
        m_fDistanceLeft -= a_fDeltaTime * 25.0f;
        if (-m_fDistanceLeft > m_fTopLimit)
            m_uiFlags &= ~1;
        SetTransform(0.0f, m_fDistanceLeft, 0.0f);
        T2GUIElement::Tick(a_fDeltaTime);
    }
}

TBOOL ACreditsLine::IsNextLineDue()
{
    return m_fDistanceLeft <= 0.0f;
}
