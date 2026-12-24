#ifndef GAME_TUNK7F20CD9C_H
#define GAME_TUNK7F20CD9C_H

#include "game/TUnk7F20E260.h"

// A HUD icon of two animated pictures that shows what its owner (0xBC)
// picked (0x... bytes, constructor fn_7F20CD9C, code in game/TUnk7F20CD9C.cpp;
// vtable lbl_800A3D18).
class TUnk7F20CD9C : public TUnk7F20DA24 {
public:
    // a_pOwner has the weapon at 0x174 and the character at 0x318.
    TUnk7F20CD9C(void *a_pOwner, TFLOAT a_fUnk) __asm__("fn_7F20CD9C");
    virtual ~TUnk7F20CD9C();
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
    void SetFadeSpeed(TFLOAT a_fUnk);

    TUnk7F20E260 *m_pUnkB4; // 0xB4
    TUnk7F20E260 *m_pUnkB8; // 0xB8
    void *m_pUnkBC;         // 0xBC: the owner
    TINT m_iUnkC0;          // 0xC0
    TFLOAT m_fUnkC4;        // 0xC4
    TINT m_iUnkC8;          // 0xC8
    TINT m_iUnkCC;          // 0xCC
    TUINT32 m_uiUnkD0;      // 0xD0
};

#endif
