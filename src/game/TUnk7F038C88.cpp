// Unit 0x7F038C88-0x7F038DD8: TUnk7F038C88.
#include <new>
#include "game/TUnk7F038C88.h"

// ---- TUnk7F038C88: a menu picture ----

TUnk7F038C88::TUnk7F038C88()
{
}

TUnk7F038C88::~TUnk7F038C88()
{
}

void TUnk7F038C88::SetSize(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Create(a_fWidth, a_fHeight);
}

void TUnk7F038C88::SetSection(T2GUITextureSection *a_pSection)
{
    m_oPicture.SetMaterial(a_pSection);
}

void TUnk7F038C88::Highlight()
{
    m_oPicture.SetColour(0xFFFF8080);
}

void TUnk7F038C88::Unhighlight()
{
    m_oPicture.SetColour(0xFFFFFFFF);
}

void TUnk7F038C88::Render()
{
    m_oPicture.Render();
    T2GUIElement::Render();
}

void TUnk7F038C88::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oPicture.GetDimensions(a_rfWidth, a_rfHeight);
}
