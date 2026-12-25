// Unit 0x7F038B90-0x7F038C88: AGUIMenuEntry.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AApplication.h"

// ---- AGUIMenuEntry: the base of the menu elements ----

AGUIMenuEntry::AGUIMenuEntry()
{
    m_bEnabled = TTRUE;
    m_pNextEntry = this;
    m_pPrevEntry = this;
}

AGUIMenuEntry::~AGUIMenuEntry() {}

void AGUIMenuEntry::Highlight() {}

void AGUIMenuEntry::Unhighlight() {}

void AGUIMenuEntry::UpdateEntry(TFLOAT a_fDeltaTime) {}

TINT AGUIMenuEntry::HandleButtons(const TUINT32 *a_puiFlags)
{
    TUINT32 uiFlags = *a_puiFlags;
    if (uiFlags & 0x20)
        return 2;
    if (uiFlags & 0x10)
        return 1;
    return 0;
}

void AGUIMenuEntry::LinkAfter(AGUIMenuEntry *a_pOther)
{
    m_pPrevEntry = a_pOther;
    m_pNextEntry = a_pOther->m_pNextEntry;
    a_pOther->m_pNextEntry = this;
    m_pNextEntry->m_pPrevEntry = this;
}

void AGUIMenuEntry::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
}
