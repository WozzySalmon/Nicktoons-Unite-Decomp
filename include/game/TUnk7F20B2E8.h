#ifndef GAME_TUNK7F20B2E8_H
#define GAME_TUNK7F20B2E8_H

#include "game/TUnk7F20E260.h"

// What the icon's owner has at 0x314 (a mode; 4 shows a special picture).
class APlayerEntity;

// A character's HUD icon with four animated pictures and two more (0x...
// bytes, constructor fn_7F20B2E8, code in game/TUnk7F20B2E8.cpp; vtable
// lbl_800A3A78).
class TUnk7F20B2E8 : public TUnk7F20DA24 {
public:
    TUnk7F20B2E8(APlayerEntity *a_pOwner, const TCHAR *a_szName) __asm__("fn_7F20B2E8");
    virtual ~TUnk7F20B2E8();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnColourAnimationEnd();

    void SetPictureColour(TUINT32 a_uiColour);
    void StartFades();
    void SetFadesRunning(TINT a_iRunning);
    void SetFaceFadeSpeed(TFLOAT a_fUnk);
    void SetTokenFadeSpeed(TFLOAT a_fUnk);
    void SetCountFadeSpeed(TFLOAT a_fUnk);
    void SetBackFadeSpeed(TFLOAT a_fUnk);

    APlayerEntity *m_pUnkB4;     // 0xB4
    TINT m_iUnkB8;               // 0xB8
    TUnk7F20E260 *m_pUnkBC;      // 0xBC
    T2GUIRectangle *m_pUnkC0;      // 0xC0
    TUnk7F20E260 *m_pUnkC4;      // 0xC4
    TUnk7F20E260 *m_pUnkC8;      // 0xC8
    T2GUIRectangle *m_pUnkCC;      // 0xCC
    TUnk7F20E260 *m_pUnkD0;      // 0xD0
    TUINT32 m_uiUnkD4;           // 0xD4
};

#endif
