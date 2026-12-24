// Unit 0x7F20D7D0-0x7F20DA24: TUnk7F20D7D0.
#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F20D7D0.h"

// ---- TUnk7F20D7D0: a two-choice prompt box ----

TFLOAT TUnk7F20D7D0::UnkStripped(TFLOAT a_fValue, TFLOAT a_fOther)
{
    if (a_fValue == 1.0f)
        return 0.0f;
    return a_fOther < -5.0f ? -5.0f : 5.0f;
}

TUnk7F20D7D0::~TUnk7F20D7D0()
{
    if (m_pUnk60) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
        m_pUnk60 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->RemoveFromParent();
        delete m_pUnk5C;
        m_pUnk5C = TNULL;
    }
    m_pUnk58->RemoveFromParent();
    delete m_pUnk58;
    m_pUnk54->RemoveFromParent();
    delete m_pUnk54;
}

void TUnk7F20D7D0::Layout()
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pUnk54->SetDimensions(fWidth, fHeight);
    TFLOAT fBorderWidth, fBorderHeight;
    m_pUnk54->GetMinimumSize(fBorderWidth, fBorderHeight);
    fWidth -= fBorderWidth * 2.0f;
    m_pUnk58->SetLayoutWidth(fWidth);
}

void TUnk7F20D7D0::Tick(TFLOAT a_fDeltaTime)
{
}

TBOOL TUnk7F20D7D0::OnKey(TINT a_iKey)
{
    if (m_iUnk4C == 1 && m_iUnk50 == 0) {
        if (m_iUnk64 == a_iKey) {
            m_iUnk50 = 2;
            return TTRUE;
        }
        if (m_iUnk68 == a_iKey) {
            m_iUnk50 = 1;
            return TTRUE;
        }
        return TFALSE;
    }
    return TFALSE;
}

TINT TUnk7F20D7D0::GetChoice()
{
    return m_iUnk50;
}
