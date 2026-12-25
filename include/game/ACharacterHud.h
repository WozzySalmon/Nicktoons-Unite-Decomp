#ifndef GAME_ACHARACTERHUD_H
#define GAME_ACHARACTERHUD_H

#include "game/AHudCharacterIcon.h"
#include "game/AHudIcon.h"
#include "game/AHudWeaponIcon.h"
#include "game/AGUIFadingText.h"

class APlayerEntity;
class T2GUIFont;

// The HUD of a character (constructor ACharacterHud::ACharacterHud, code in
// game/ACharacterHud.cpp; vtable _vt.13ACharacterHud): the icons of AHudCharacterIcon,
// two AHudIcon and AHudWeaponIcon, which its functions pass the orders
// on to. ACamera.h has an older partial declaration of this class.
class ACharacterHud : public T2GUIElement {
public:
    // a_vNameOffset moves the name; a_fAngle turns the icons (the power
    // bar turns back by as much); a_iIndex goes to the two bars.
    ACharacterHud(APlayerEntity *a_pOwner, TVector2 a_vNameOffset, TFLOAT a_fWidth,
                 TFLOAT a_fHeight, TFLOAT a_fAngle, TINT a_iNameAnchor, TINT a_iNamePivot,
                 TINT a_iIndex);
    virtual ~ACharacterHud();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void ShowWeapon();
    void ShowWeaponHeld();
    void ReleaseWeapon();
    void ShowCharacter();
    void StartFades();
    void SetFadesRunning(TINT a_iRunning);
    void SetTargetAlphas(TFLOAT a_fAlpha);
    void SetWeaponAttachment(TINT a_iAnchor, TINT a_iPivot);
    void SetWeaponScale(TFLOAT a_fScale);
    // Shows the player's name (from its id at 0x314) in the player's
    // colour.
    void UpdateName();

    APlayerEntity *m_pOwner;   // 0x4C
    T2GUIRectangle *m_pRoot;    // 0x50: the holder of the others
    AHudCharacterIcon *m_pCharacterIcon;    // 0x54
    AHudIcon *m_pHealthIcon;    // 0x58
    AHudIcon *m_pEnergyIcon;    // 0x5C
    T2GUIRectangle *m_pBarHolder;    // 0x60: the holder of the two bars
    AHudWeaponIcon *m_pWeaponIcon;    // 0x64
    T2GUIRectangle *m_pWeaponHolder;    // 0x68: the holder of AHudWeaponIcon
    AGUIFadingText *m_pName;     // 0x6C: the player's name
    T2GUIFont *m_pFont;     // 0x70
    TFLOAT m_fUnk74;           // 0x74
    TINT m_iUnk78;             // 0x78
    TFLOAT m_fUnk7C;           // 0x7C
};

#endif
