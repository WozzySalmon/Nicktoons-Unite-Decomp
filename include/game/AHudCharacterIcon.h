#ifndef GAME_AHUDCHARACTERICON_H
#define GAME_AHUDCHARACTERICON_H

#include "game/AGUIFadingPicture.h"

// What the icon's owner has at 0x314 (a mode; 4 shows a special picture).
class APlayerEntity;

// A character's HUD icon with four animated pictures and two more (0x...
// bytes, constructor fn_7F20B2E8, code in game/AHudCharacterIcon.cpp; vtable
// lbl_800A3A78).
class AHudCharacterIcon : public AGUIFader {
public:
    AHudCharacterIcon(APlayerEntity *a_pOwner, const TCHAR *a_szName);
    virtual ~AHudCharacterIcon();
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
    AGUIFadingPicture *m_pUnkBC;      // 0xBC
    T2GUIRectangle *m_pUnkC0;      // 0xC0
    AGUIFadingPicture *m_pUnkC4;      // 0xC4
    AGUIFadingPicture *m_pUnkC8;      // 0xC8
    T2GUIRectangle *m_pUnkCC;      // 0xCC
    AGUIFadingPicture *m_pUnkD0;      // 0xD0
    TUINT32 m_uiUnkD4;           // 0xD4
};

#endif
