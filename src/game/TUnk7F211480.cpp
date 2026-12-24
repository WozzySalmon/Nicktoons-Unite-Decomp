// Unit 0x7F211480-0x7F21171C: TUnk7F211480.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F211480.h"

// ---- TUnk7F211480: a menu entry with a picture ----

TUnk7F211480::TUnk7F211480()
{
    m_pPicture = TNULL;
    m_iUnk5C = 0;
    m_fUnk60 = 0.0f;
}

TUnk7F211480::~TUnk7F211480()
{
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        if (m_pPicture)
            delete m_pPicture;
        m_pPicture = TNULL;
    }
}

void TUnk7F211480::CreatePicture(const TUnk7F211560Record *a_pRecord)
{
    m_fUnk60 = a_pRecord->m_fUnkC;
    m_pPicture = new T2GUIRectangle();
    m_pPicture->Create(a_pRecord->m_fWidth, a_pRecord->m_fHeight);
    SetMaterial(m_pPicture, a_pRecord->m_pMaterial);
    m_pPicture->m_iUnk3C = a_pRecord->m_uiColour;
    m_pPicture->m_iUnk30 = m_pPicture->m_iUnk2C = 4;
    m_pPicture->m_uiFlags |= 1;
}

void TUnk7F211480::Highlight()
{
    T2GUIRectangle *pPicture = m_pPicture;
    pPicture->RemoveFromParent();
    AddChildTail(m_pPicture);
    m_iUnk5C = 1;
}

void TUnk7F211480::Unhighlight()
{
    T2GUIRectangle *pPicture = m_pPicture;
    pPicture->RemoveFromParent();
    m_iUnk5C = 0;
}

void TUnk7F211480::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
}

void TUnk7F211480::Render()
{
    T2GUIElement::Render();
}

TFLOAT TUnk7F211480::Unk17()
{
    return m_fUnk60;
}

TFLOAT TUnk7F211480::Unk18()
{
    return m_fUnk60;
}

void TUnk7F211480::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pPicture->GetDimensions(a_rfWidth, a_rfHeight);
}

void TUnk7F211480::UpdateEntry(TFLOAT a_fUnk)
{
    TUnk7F038B90::UpdateEntry(a_fUnk);
}

TINT TUnk7F211480::HasText()
{
    return 0;
}
