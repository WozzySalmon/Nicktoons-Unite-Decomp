// Unit 0x7F038C88-0x7F038DD8: AGUIPicture.
#include <new>
#include "game/AGUIPicture.h"

// ---- AGUIPicture: a menu picture ----

AGUIPicture::AGUIPicture()
{
}

AGUIPicture::~AGUIPicture()
{
}

void AGUIPicture::SetSize(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Create(a_fWidth, a_fHeight);
}

void AGUIPicture::SetSection(T2GUITextureSection *a_pSection)
{
    m_oPicture.SetMaterial(a_pSection);
}

void AGUIPicture::Highlight()
{
    m_oPicture.SetColour(0xFFFF8080);
}

void AGUIPicture::Unhighlight()
{
    m_oPicture.SetColour(0xFFFFFFFF);
}

void AGUIPicture::Render()
{
    m_oPicture.Render();
    T2GUIElement::Render();
}

void AGUIPicture::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oPicture.GetDimensions(a_rfWidth, a_rfHeight);
}
