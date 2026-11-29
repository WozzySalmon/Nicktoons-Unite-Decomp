// Unit 0x7F284820-0x7F284E8C (was game/Unk7F284820.cpp):
// TGUITextureAnimation (include/toshi/TGUITextureAnimation.h).

#include <new>
#include "toshi/TGUITextureAnimation.h"

TFLOAT fmodf(TFLOAT a_fA, TFLOAT a_fB) __asm__("fn_7F3117CC");

TDEFINE_CLASS(TGUITextureAnimation, TGUITextureSection, 0x10000, 4);

TGUITextureAnimation::TGUITextureAnimation()
    : m_fFrequency(1.0f)
    , m_aFrames(10, 0)
{
}

TGUITextureAnimation::TGUITextureAnimation(TINT16 a_iTexture, const TPString8 &a_rcName, TINT a_iNumFrames,
                                           TFLOAT a_fFrequency, TINT a_iX, TINT a_iY, TINT a_iWidth,
                                           TINT a_iHeight, TINT a_iRotation, TBOOL a_bWrap, TBOOL a_bMirrorX,
                                           TBOOL a_bMirrorY)
    : TGUITextureSection(a_iTexture, a_rcName, a_iX, a_iY, a_iWidth, a_iHeight, a_iRotation, a_bWrap, a_bMirrorX,
                         a_bMirrorY)
    , m_fFrequency(a_fFrequency)
    , m_aFrames(10, 0)
{
    TArray<Frame> &rFrames = m_aFrames;
    if (a_iNumFrames > 0) {
        rFrames.Resize(a_iNumFrames);
    }
    rFrames.SetSize(a_iNumFrames);
}

TGUITextureAnimation::TGUITextureAnimation(const TGUITextureAnimation &a_rcOther)
    : TGUITextureSection(a_rcOther)
    , m_fFrequency(a_rcOther.m_fFrequency)
    , m_aFrames(a_rcOther.m_aFrames)
{
    TArray<Frame> &rFrames = m_aFrames;
    const TArray<Frame> &rOther = a_rcOther.m_aFrames;
    Frame *pDst = rFrames.m_pData;
    const Frame *pSrc = rOther.m_pData;
    for (TINT i = 0; i < rFrames.Size(); i++) {
        pDst[i] = pSrc[i];
    }
}

TGUITextureAnimation::~TGUITextureAnimation()
{
}

TGUITextureAnimation *TGUITextureAnimation::Clone() const
{
    return new TGUITextureAnimation(*this);
}

void TGUITextureAnimation::GetBBox(TUINT16 &a_rX, TUINT16 &a_rY, TUINT16 &a_rWidth, TUINT16 &a_rHeight, TFLOAT a_fTime) const
{
    if (m_aFrames.Size() == 0) {
        a_rX = m_uiX;
        a_rY = m_uiY;
        a_rWidth = m_uiWidth;
        a_rHeight = m_uiHeight;
    } else {
        const Frame &rcFrame = m_aFrames[TINT(fmodf(a_fTime, m_fFrequency * TFLOAT(m_aFrames.Size())) / m_fFrequency)];
        a_rX = rcFrame.uiX;
        a_rY = rcFrame.uiY;
        a_rWidth = rcFrame.uiWidth;
        a_rHeight = rcFrame.uiHeight;
    }
}

void TGUITextureAnimation::GetBBox(TUINT16 &a_rX, TUINT16 &a_rY, TUINT16 &a_rWidth, TUINT16 &a_rHeight, TINT a_iFrame) const
{
    if (a_iFrame == 0) {
        a_rX = m_uiX;
        a_rY = m_uiY;
        a_rWidth = m_uiWidth;
        a_rHeight = m_uiHeight;
    } else {
        const Frame &rcFrame = m_aFrames[a_iFrame - 1];
        a_rX = rcFrame.uiX;
        a_rY = rcFrame.uiY;
        a_rWidth = rcFrame.uiWidth;
        a_rHeight = rcFrame.uiHeight;
    }
}

void TGUITextureAnimation::SetBBox(TUINT16 a_uiX, TUINT16 a_uiY, TUINT16 a_uiWidth, TUINT16 a_uiHeight, TINT a_iFrame)
{
    if (a_iFrame == 0) {
        m_uiX = a_uiX;
        m_uiY = a_uiY;
        m_uiWidth = a_uiWidth;
        m_uiHeight = a_uiHeight;
    } else {
        Frame &rFrame = m_aFrames[a_iFrame - 1];
        rFrame.uiX = a_uiX;
        rFrame.uiY = a_uiY;
        rFrame.uiWidth = a_uiWidth;
        rFrame.uiHeight = a_uiHeight;
    }
}
