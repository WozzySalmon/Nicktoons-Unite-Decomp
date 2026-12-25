#ifndef GAME_AGUIFADINGPICTURE_H
#define GAME_AGUIFADINGPICTURE_H

#include "game/AGUIFader.h"
#include "game/ALoadingScreenState.h"

// A picture element (0x124 bytes, constructor AGUIFadingPicture::AGUIFadingPicture, code in
// game/AGUIFadingPicture.cpp): a colour and alpha animation (AGUIFader) that
// passes everything to its picture, a T2GUIRectangle at 0xB4.
class AGUIFadingPicture : public AGUIFader {
public:
    AGUIFadingPicture();
    virtual ~AGUIFadingPicture();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual void SetBaseColour(TUINT32 a_uiColour);
    virtual TUINT32 GetBaseColour();
    virtual void SetAnimatedAlpha(TFLOAT a_fAlpha);
    virtual TFLOAT GetAnimatedAlpha();

    void SetSize(TFLOAT a_fWidth, TFLOAT a_fHeight);
    void SetPicture(T2GUITextureSection *a_pMaterial);

    T2GUIRectangle m_oPicture; // 0xB4
};

#endif
