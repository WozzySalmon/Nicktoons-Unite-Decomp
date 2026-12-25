#ifndef GAME_AGUIPICTURE_H
#define GAME_AGUIPICTURE_H

#include "game/T2GUIElement.h"
#include "game/T2GUIRectangle.h"

class T2GUITextureSection;

// A menu picture (0xC8 bytes, vtable _vt.11AGUIPicture, code in
// game/AGUIAnimatedPicture.cpp): the menu element base with a picture at 0x58,
// tinted 0xFFFF8080 while highlighted. Some headers (game/ACamera.h,
// src/game/AGameState.cpp) still declare stand-ins of it.
class AGUIPicture : public AGUIMenuEntry {
public:
    AGUIPicture();
    virtual ~AGUIPicture();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Highlight();
    virtual void Unhighlight();

    void SetSize(TFLOAT a_fWidth, TFLOAT a_fHeight);
    void SetSection(T2GUITextureSection *a_pSection);
    // Calls through it are virtual (the message box in game/AMessageBoxHudElement.cpp).
    T2GUIRectangle *GetPicture() TSTRIPPED;

    T2GUIRectangle m_oPicture; // 0x58
};

inline T2GUIRectangle *AGUIPicture::GetPicture()
{
    return &m_oPicture;
}

#endif
