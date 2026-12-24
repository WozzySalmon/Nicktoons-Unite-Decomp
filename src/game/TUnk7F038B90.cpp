// Unit 0x7F038B90-0x7F038C88: TUnk7F038B90.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AApplication.h"

// ---- TUnk7F038B90: the base of the menu elements ----

TUnk7F038B90::TUnk7F038B90()
{
    m_bEnabled = TTRUE;
    m_pUnk4C = this;
    m_pUnk50 = this;
}

TUnk7F038B90::~TUnk7F038B90() {}

void TUnk7F038B90::Highlight() {}

void TUnk7F038B90::Unhighlight() {}

void TUnk7F038B90::UpdateEntry(TFLOAT a_fUnk) {}

TINT TUnk7F038B90::Unk14(const TUINT32 *a_puiFlags)
{
    TUINT32 uiFlags = *a_puiFlags;
    if (uiFlags & 0x20)
        return 2;
    if (uiFlags & 0x10)
        return 1;
    return 0;
}

void TUnk7F038B90::LinkAfter(TUnk7F038B90 *a_pOther)
{
    m_pUnk50 = a_pOther;
    m_pUnk4C = a_pOther->m_pUnk4C;
    a_pOther->m_pUnk4C = this;
    m_pUnk4C->m_pUnk50 = this;
}

void TUnk7F038B90::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
}
