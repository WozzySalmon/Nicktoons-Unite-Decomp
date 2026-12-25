// Unit 0x7F211480-0x7F21171C: AGUIPictureEntry.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALoadingScreenState.h"
#include "game/AGUIPictureEntry.h"

// ---- AGUIPictureEntry: a menu entry with a picture ----

AGUIPictureEntry::AGUIPictureEntry()
{
    m_pPicture = TNULL;
    m_iHighlighted = 0;
    m_fMargin = 0.0f;
}

AGUIPictureEntry::~AGUIPictureEntry()
{
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        if (m_pPicture)
            delete m_pPicture;
        m_pPicture = TNULL;
    }
}

void AGUIPictureEntry::CreatePicture(const AGUIPictureEntryRecord *a_pRecord)
{
    m_fMargin = a_pRecord->m_fMargin;
    m_pPicture = new T2GUIRectangle();
    m_pPicture->Create(a_pRecord->m_fWidth, a_pRecord->m_fHeight);
    m_pPicture->SetMaterial(a_pRecord->m_pMaterial);
    m_pPicture->m_iColour = a_pRecord->m_uiColour;
    m_pPicture->m_iPivot = m_pPicture->m_iAnchor = 4;
    m_pPicture->m_uiFlags |= 1;
}

void AGUIPictureEntry::Highlight()
{
    T2GUIRectangle *pPicture = m_pPicture;
    pPicture->RemoveFromParent();
    AddChildTail(m_pPicture);
    m_iHighlighted = 1;
}

void AGUIPictureEntry::Unhighlight()
{
    T2GUIRectangle *pPicture = m_pPicture;
    pPicture->RemoveFromParent();
    m_iHighlighted = 0;
}

void AGUIPictureEntry::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
}

void AGUIPictureEntry::Render()
{
    T2GUIElement::Render();
}

TFLOAT AGUIPictureEntry::GetMarginTop()
{
    return m_fMargin;
}

TFLOAT AGUIPictureEntry::GetMarginBottom()
{
    return m_fMargin;
}

void AGUIPictureEntry::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pPicture->GetDimensions(a_rfWidth, a_rfHeight);
}

void AGUIPictureEntry::UpdateEntry(TFLOAT a_fDeltaTime)
{
    AGUIMenuEntry::UpdateEntry(a_fDeltaTime);
}

TINT AGUIPictureEntry::HasText()
{
    return 0;
}
