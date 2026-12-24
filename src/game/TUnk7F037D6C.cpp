// Unit 0x7F037D6C-0x7F03800C: TUnk7F037D6C.
#include <new>
#include "game/ASoundManager.h"
#include "game/TUnk7F037D6C.h"

// ---- TUnk7F037D6C: an animated picture ----

TUnk7F037D6C::TUnk7F037D6C(TINT a_iNumFrames, TFLOAT a_fFrameTime)
    : m_ppFrames(TNULL), m_iNumFrames(a_iNumFrames), m_iFrame(0), m_fFrameTime(a_fFrameTime),
      m_fTimeLeft(a_fFrameTime)
{
    m_ppFrames = new T2GUITextureSection *[a_iNumFrames];
}

TUnk7F037D6C::~TUnk7F037D6C()
{
    if (m_ppFrames)
        delete[] m_ppFrames;
}

void TUnk7F037D6C::SetPictureSize(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Create(a_fWidth, a_fHeight);
}

void TUnk7F037D6C::SetFramePicture(TINT a_iIndex, T2GUITextureSection *a_pEntry)
{
    if (a_iIndex == 0)
        m_oPicture.SetMaterial(a_pEntry);
    m_ppFrames[a_iIndex] = a_pEntry;
}

void TUnk7F037D6C::Highlight()
{
    m_oPicture.SetColour(0xFFFF8080);
}

void TUnk7F037D6C::Unhighlight()
{
    m_oPicture.SetColour(0xFFFFFFFF);
}

void TUnk7F037D6C::Render()
{
    m_oPicture.Render();
    T2GUIElement::Render();
}

void TUnk7F037D6C::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oPicture.GetDimensions(a_rfWidth, a_rfHeight);
}

void TUnk7F037D6C::UpdateEntry(TFLOAT a_fDeltaTime)
{
    m_fTimeLeft -= a_fDeltaTime;
    if (m_fTimeLeft <= 0.0f) {
        m_fTimeLeft = m_fFrameTime;
        m_oPicture.SetMaterial(m_ppFrames[m_iFrame++]);
        if (m_iFrame >= m_iNumFrames)
            m_iFrame = 0;
    }
}

void TUnk7F037D6C::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    T2GUIElement::SetDimensions(a_fWidth, a_fHeight);
    m_oPicture.SetDimensions(a_fWidth, a_fHeight);
}
