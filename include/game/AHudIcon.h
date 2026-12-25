#ifndef GAME_AHUDICON_H
#define GAME_AHUDICON_H

#include "game/AGUIFadingPicture.h"

// A HUD icon made of two animated pictures (0xCC bytes, constructor
// AHudIcon::AHudIcon, code in game/AHudIcon.cpp; vtable _vt.8AHudIcon): a frame
// (0xB8), a copy of it (0xBC) and the icon (0xC4) in a holder (0xC8). It
// adds slot 18, which starts or stops both pictures' animations.
class AHudIcon : public AGUIFader {
public:
    AHudIcon(TINT a_iPlayerIndex, const TCHAR *a_szName);
    virtual ~AHudIcon();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnColourAnimationEnd();
    virtual void StartColourAnimations(TINT a_iActive);

    // Sets the pictures' colour.
    void SetFrontColour(TUINT32 a_uiColour);
    // Sets the second picture's colour.
    void SetBackColour(TUINT32 a_uiColour);
    void SetFraction(TINT a_iUnk, TFLOAT a_fUnk);
    void SetIconFadesRunning(TINT a_iRunning);
    void SetFrontTargetAlpha(TFLOAT a_fFrontTargetAlpha);
    void SetBackTargetAlpha(TFLOAT a_fAlpha);
    void StartIconFades();

    TINT m_iPlayerIndex;               // 0xB4
    AGUIFadingPicture *m_pPicture1;      // 0xB8
    AGUIFadingPicture *m_pPicture2;      // 0xBC
    TUINT32 m_uiFrontColour;           // 0xC0
    T2GUIRectangle *m_pHolder2;      // 0xC4
    T2GUIRectangle *m_pHolder1;      // 0xC8
};

#endif
