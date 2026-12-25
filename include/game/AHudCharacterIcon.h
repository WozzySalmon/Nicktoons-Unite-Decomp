#ifndef GAME_AHUDCHARACTERICON_H
#define GAME_AHUDCHARACTERICON_H

#include "game/AGUIFadingPicture.h"

// What the icon's owner has at 0x314 (a mode; 4 shows a special picture).
class APlayerEntity;

// A character's HUD icon with four animated pictures and two more (0x...
// bytes, constructor AHudCharacterIcon::AHudCharacterIcon, code in game/AHudCharacterIcon.cpp;
// vtable _vt.17AHudCharacterIcon).
class AHudCharacterIcon : public AGUIFader {
public:
    AHudCharacterIcon(APlayerEntity *a_pOwner, const TCHAR *a_szName);
    virtual ~AHudCharacterIcon();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnColourAnimationEnd();

    void SetPictureColour(TUINT32 a_uiColour);
    void StartFades();
    void SetFadesRunning(TINT a_iRunning);
    void SetFaceTargetAlpha(TFLOAT a_fFaceTargetAlpha);
    void SetTokenTargetAlpha(TFLOAT a_fTokenTargetAlpha);
    void SetCountTargetAlpha(TFLOAT a_fCountTargetAlpha);
    void SetBackTargetAlpha(TFLOAT a_fAlpha);

    APlayerEntity *m_pPlayer;     // 0xB4
    TINT m_iShownCharacter;               // 0xB8
    AGUIFadingPicture *m_pPortrait;      // 0xBC
    T2GUIRectangle *m_pPortraitHolder;      // 0xC0
    AGUIFadingPicture *m_pBack;      // 0xC4
    AGUIFadingPicture *m_pArrowBar;      // 0xC8
    T2GUIRectangle *m_pArrowBarHolder;      // 0xCC
    AGUIFadingPicture *m_pCircle;      // 0xD0
    TUINT32 m_uiBackColour;           // 0xD4
};

#endif
