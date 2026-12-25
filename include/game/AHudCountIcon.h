#ifndef GAME_AHUDCOUNTICON_H
#define GAME_AHUDCOUNTICON_H

#include "game/AGUIFader.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"

// A HUD icon with six children and a counter that runs while it is shown
// (constructor AHudCountIcon::AHudCountIcon, code in game/AHudCountIcon.cpp; vtable
// _vt.13AHudCountIcon).
class AHudCountIcon : public AGUIFader {
public:
    AHudCountIcon(TINT a_iTarget, TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~AHudCountIcon();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();

    // Starts (1) or stops the sound that goes with it.
    void SetCountSound(TINT a_iOn);

    AGUIFadingText *m_pText1;    // 0xB4
    T2GUIRectangle *m_pText1Holder;    // 0xB8
    AGUIFadingText *m_pText2;    // 0xBC
    T2GUIRectangle *m_pText2Holder;    // 0xC0
    AGUIFadingPicture *m_pPicture;    // 0xC4
    T2GUIRectangle *m_pPictureHolder;    // 0xC8
    AHudRollingCounter m_oCounter; // 0xCC
};

#endif
