#ifndef GAME_AHUDCOUNTICON_H
#define GAME_AHUDCOUNTICON_H

#include "game/TUnk7F219FDC.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"

// A HUD icon with six children and a counter that runs while it is shown
// (constructor fn_7F20E668, code in game/AHudCountIcon.cpp; vtable lbl_800A4188).
class AHudCountIcon : public AGUIFader {
public:
    AHudCountIcon(TINT a_iUnk, TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~AHudCountIcon();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();

    // Starts (1) or stops the sound that goes with it.
    void SetCountSound(TINT a_iOn);

    AGUIFadingText *m_pUnkB4;    // 0xB4
    T2GUIRectangle *m_pUnkB8;    // 0xB8
    AGUIFadingText *m_pUnkBC;    // 0xBC
    T2GUIRectangle *m_pUnkC0;    // 0xC0
    AGUIFadingPicture *m_pUnkC4;    // 0xC4
    T2GUIRectangle *m_pUnkC8;    // 0xC8
    TUnk7F20E668Counter m_oCounter; // 0xCC
};

#endif
