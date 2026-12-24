#ifndef GAME_TUNK7F204E20_H
#define GAME_TUNK7F204E20_H

#include "game/TUnk7F20B2E8.h"
#include "game/TUnk7F203F38.h"
#include "game/TUnk7F20CD9C.h"
#include "game/TUnk7F20E4B0.h"

class APlayerEntity;
class TUnk801956C0;

// The HUD of a character (constructor fn_7F204E20, code in
// game/TUnk7F204E20.cpp; vtable lbl_800A35D8): the icons of TUnk7F20B2E8,
// two TUnk7F203F38 and TUnk7F20CD9C, which its functions pass the orders
// on to. ACamera.h has an older partial declaration of this class.
class TUnk7F204E20 : public T2GUIElement {
public:
    // a_vNameOffset moves the name; a_fAngle turns the icons (the power
    // bar turns back by as much); a_iIndex goes to the two bars.
    TUnk7F204E20(APlayerEntity *a_pOwner, TVector2 a_vNameOffset, TFLOAT a_fWidth,
                 TFLOAT a_fHeight, TFLOAT a_fAngle, TINT a_iNameAnchor, TINT a_iNamePivot,
                 TINT a_iIndex) __asm__("fn_7F204E20");
    virtual ~TUnk7F204E20();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void ShowWeapon();
    void ShowWeaponHeld();
    void ReleaseWeapon();
    void ShowCharacter();
    void StartFades();
    void SetFadesRunning(TINT a_iRunning);
    void SetFadeSpeeds(TFLOAT a_fUnk);
    void SetWeaponAttachment(TINT a_iAnchor, TINT a_iPivot);
    void SetWeaponScale(TFLOAT a_fScale);
    // Shows the player's name (from its id at 0x314) in the player's
    // colour.
    void UpdateName();

    APlayerEntity *m_pOwner;   // 0x4C
    T2GUIRectangle *m_pUnk50;    // 0x50: the holder of the others
    TUnk7F20B2E8 *m_pUnk54;    // 0x54
    TUnk7F203F38 *m_pUnk58;    // 0x58
    TUnk7F203F38 *m_pUnk5C;    // 0x5C
    T2GUIRectangle *m_pUnk60;    // 0x60: the holder of the two bars
    TUnk7F20CD9C *m_pUnk64;    // 0x64
    T2GUIRectangle *m_pUnk68;    // 0x68: the holder of TUnk7F20CD9C
    TUnk7F20E4B0 *m_pName;     // 0x6C: the player's name
    TUnk801956C0 *m_pFont;     // 0x70
    TFLOAT m_fUnk74;           // 0x74
    TINT m_iUnk78;             // 0x78
    TFLOAT m_fUnk7C;           // 0x7C
};

#endif
