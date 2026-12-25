#ifndef GAME_ACHARACTERHUDELEMENT_H
#define GAME_ACHARACTERHUDELEMENT_H

#include "game/AHudElement.h"
#include "toshi/TVector2.h"

class ACharacterHud;
class AHudIcon;
class AHudWeaponIcon;
class APlayerEntity;

// The single-GUI-element HUD element built by ACharacterHudElement::ACharacterHudElement.
class ACharacterHudElement : public AHudElement {
public:
    ACharacterHudElement(APlayerEntity *a_pPlayer, TVector2 a_oPos, TVector2 a_oSize,
                 TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6);
    virtual ~ACharacterHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    void ShowWeaponPicture();
    void ShowWeaponPictureHeld();
    void ReleaseWeaponPicture();
    void ShowCharacterPicture();
    void StartFades();
    // These wrappers leave r4/f1 for the GUI call (ANickToonsWorldState
    // passes a flag or a float).
    void SetFadesRunning(TINT a_iFlag);
    void SetTargetAlphas(TFLOAT a_fValue);
    void SetWeaponAttachment(TINT a_iAnchor, TINT a_iPivot);
    void SetWeaponScale(TFLOAT a_fScale);
    AHudWeaponIcon *GetWeaponIcon();
    AHudIcon *GetHealthIcon();

    ACharacterHud *m_pElement; // 0x18
};

#endif
