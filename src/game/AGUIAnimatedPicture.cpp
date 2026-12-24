// Unit 0x7F037D6C-0x7F03800C: AGUIAnimatedPicture.
#include <new>
#include "game/ASoundManager.h"
#include "game/AGUIAnimatedPicture.h"

// ---- AGUIAnimatedPicture: an animated picture ----

AGUIAnimatedPicture::AGUIAnimatedPicture(TINT a_iNumFrames, TFLOAT a_fFrameTime)
    : m_ppFrames(TNULL), m_iNumFrames(a_iNumFrames), m_iFrame(0), m_fFrameTime(a_fFrameTime),
      m_fTimeLeft(a_fFrameTime)
{
    m_ppFrames = new T2GUITextureSection *[a_iNumFrames];
}

AGUIAnimatedPicture::~AGUIAnimatedPicture()
{
    if (m_ppFrames)
        delete[] m_ppFrames;
}

void AGUIAnimatedPicture::SetPictureSize(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Create(a_fWidth, a_fHeight);
}

void AGUIAnimatedPicture::SetFramePicture(TINT a_iIndex, T2GUITextureSection *a_pEntry)
{
    if (a_iIndex == 0)
        m_oPicture.SetMaterial(a_pEntry);
    m_ppFrames[a_iIndex] = a_pEntry;
}

void AGUIAnimatedPicture::Highlight()
{
    m_oPicture.SetColour(0xFFFF8080);
}

void AGUIAnimatedPicture::Unhighlight()
{
    m_oPicture.SetColour(0xFFFFFFFF);
}

void AGUIAnimatedPicture::Render()
{
    m_oPicture.Render();
    T2GUIElement::Render();
}

void AGUIAnimatedPicture::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oPicture.GetDimensions(a_rfWidth, a_rfHeight);
}

void AGUIAnimatedPicture::UpdateEntry(TFLOAT a_fDeltaTime)
{
    m_fTimeLeft -= a_fDeltaTime;
    if (m_fTimeLeft <= 0.0f) {
        m_fTimeLeft = m_fFrameTime;
        m_oPicture.SetMaterial(m_ppFrames[m_iFrame++]);
        if (m_iFrame >= m_iNumFrames)
            m_iFrame = 0;
    }
}

void AGUIAnimatedPicture::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    T2GUIElement::SetDimensions(a_fWidth, a_fHeight);
    m_oPicture.SetDimensions(a_fWidth, a_fHeight);
}
