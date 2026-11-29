#ifndef TOSHI_TGUITEXTUREANIMATION_H
#define TOSHI_TGUITEXTUREANIMATION_H

#include "toshi/TArray.h"
#include "toshi/TGUITextureSection.h"

// An animated texture section ("[textureanimations]" blocks): a list of
// rectangles shown for m_fFrequency seconds each, as in OpenBarnyard
// (TGUI/TGUITextureAnimation.h). Frame 0 is the section itself; the frames
// of m_aFrames start at 1. 0x38 bytes. The code is in
// src/toshi/TGUITextureAnimation.cpp.
class TGUITextureAnimation : public TGUITextureSection {
    TDECLARE_CLASS();

    friend class TGUITextureAnimationBlock;

public:
    struct Frame {
        Frame()
            : uiX(0)
            , uiY(0)
            , uiWidth(0)
            , uiHeight(0)
        {
        }

        Frame &operator=(const Frame &a_rOther)
        {
            uiX = a_rOther.uiX;
            uiY = a_rOther.uiY;
            uiWidth = a_rOther.uiWidth;
            uiHeight = a_rOther.uiHeight;
            return *this;
        }

        TUINT16 uiX;      // 0x0
        TUINT16 uiY;      // 0x2
        TUINT16 uiWidth;  // 0x4
        TUINT16 uiHeight; // 0x6
    };

    TGUITextureAnimation();
    TGUITextureAnimation(TINT16 a_iTexture, const TPString8 &a_rcName, TINT a_iNumFrames, TFLOAT a_fFrequency,
                         TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TINT a_iRotation,
                         TBOOL a_bWrap, TBOOL a_bMirrorX, TBOOL a_bMirrorY) __asm__("fn_7F2848F4");
    TGUITextureAnimation(const TGUITextureAnimation &a_rcOther) __asm__("fn_7F284A74");
    virtual ~TGUITextureAnimation();

    virtual TGUITextureAnimation *Clone() const __asm__("fn_7F284BDC");
    virtual void GetBBox(TUINT16 &a_rX, TUINT16 &a_rY, TUINT16 &a_rWidth, TUINT16 &a_rHeight, TFLOAT a_fTime) const __asm__("fn_7F284C20");
    virtual void GetBBox(TUINT16 &a_rX, TUINT16 &a_rY, TUINT16 &a_rWidth, TUINT16 &a_rHeight, TINT a_iFrame) const __asm__("fn_7F284CFC");
    virtual void SetBBox(TUINT16 a_uiX, TUINT16 a_uiY, TUINT16 a_uiWidth, TUINT16 a_uiHeight, TINT a_iFrame) __asm__("fn_7F284D5C");

    TFLOAT m_fFrequency;    // 0x24: duration of a frame
    TArray<Frame> m_aFrames; // 0x28
};

#endif
