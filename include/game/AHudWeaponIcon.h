#ifndef GAME_AHUDWEAPONICON_H
#define GAME_AHUDWEAPONICON_H

#include "game/AGUIFadingPicture.h"

class APlayerEntity;
// A HUD icon of two animated pictures that shows what its owner (0xBC)
// picked (0x... bytes, constructor AHudWeaponIcon::AHudWeaponIcon, code in game/AHudWeaponIcon.cpp;
// vtable _vt.14AHudWeaponIcon).
class AHudWeaponIcon : public AGUIFader {
public:
    // a_pOwner has the weapon at 0x174 and the character at 0x318.
    AHudWeaponIcon(APlayerEntity *a_pOwner, TFLOAT a_fAngle);
    virtual ~AHudWeaponIcon();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnColourAnimationEnd();

    // Colours the first picture: the huddata weapon colour with the second
    // picture's alpha (a_iMode 1) or white with its own alpha.
    void SetWarningColour(TINT a_iMode);
    void CheckWeaponTimeOut();
    void ShowCharacter();
    void ShowWeapon();
    void ShowWeaponHeld();
    void ReleaseWeapon();
    // Show (1) or hide the first picture / the second.
    void ShowCharacterPicture(TINT a_iShown);
    void ShowWeaponPicture(TINT a_iShown);
    void StartFades();
    void SetFadesRunning(TINT a_iRunning);
    // Scale the first picture / the second.
    void ScaleCharacterPicture(TFLOAT a_fScale);
    void ScaleWeaponPicture(TFLOAT a_fScale);
    void SetCharacterAttachment(TINT a_iAnchor, TINT a_iPivot);
    // Switches the first picture between the character's two pictures.
    void SetCharacterMode(TINT a_iMode);
    void SetTargetAlpha(TFLOAT a_fAlpha);

    AGUIFadingPicture *m_pPicture1; // 0xB4
    AGUIFadingPicture *m_pPicture2; // 0xB8
    APlayerEntity *m_pIconOwner;         // 0xBC: the owner
    TINT m_iSlot;          // 0xC0
    TFLOAT m_fShownTime;        // 0xC4
    TINT m_iWeaponHeld;          // 0xC8
    TINT m_iCharacterMode;          // 0xCC
    TUINT32 m_uiUnkD0;      // 0xD0
};

#endif
