#ifndef GAME_TUNK7F203F38_H
#define GAME_TUNK7F203F38_H

#include "game/TUnk7F20E260.h"

// A HUD icon made of two animated pictures (0xCC bytes, constructor
// fn_7F203F38, code in game/TUnk7F203F38.cpp; vtable lbl_800A3340): a frame
// (0xB8), a copy of it (0xBC) and the icon (0xC4) in a holder (0xC8). It
// adds slot 18, which starts or stops both pictures' animations.
class TUnk7F203F38 : public TUnk7F20DA24 {
public:
    TUnk7F203F38(TINT a_iUnk, const TCHAR *a_szName) __asm__("fn_7F203F38");
    virtual ~TUnk7F203F38();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnColourAnimationEnd();
    virtual void StartColourAnimations(TINT a_iActive);

    // Sets the pictures' colour.
    void SetFrontColour(TUINT32 a_uiColour);
    // Sets the second picture's colour.
    void SetBackColour(TUINT32 a_uiColour);
    void SetFraction(TINT a_iUnk, TFLOAT a_fUnk);
    void SetIconFadesRunning(TINT a_iRunning);
    void SetFrontFadeSpeed(TFLOAT a_fUnk);
    void SetBackFadeSpeed(TFLOAT a_fUnk);
    void StartIconFades();

    TINT m_iUnkB4;               // 0xB4
    TUnk7F20E260 *m_pUnkB8;      // 0xB8
    TUnk7F20E260 *m_pUnkBC;      // 0xBC
    TUINT32 m_uiUnkC0;           // 0xC0
    T2GUIRectangle *m_pUnkC4;      // 0xC4
    T2GUIRectangle *m_pUnkC8;      // 0xC8
};

#endif
