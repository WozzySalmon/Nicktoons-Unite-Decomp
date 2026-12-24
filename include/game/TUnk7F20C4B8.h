#ifndef GAME_TUNK7F20C4B8_H
#define GAME_TUNK7F20C4B8_H

#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"

class APlayerEntity;
class TUnk801956C0;

// A player's HUD icon (0x118 bytes, vtable lbl_800A3C08, code in
// game/TUnk7F20C4B8.cpp): the player's character portrait twice, a
// "SelectArrow" picture in the controller's colour and a number text.
class TUnk7F20C4B8 : public TUnk7F20DA24 {
public:
    // The icon of a_pPlayer (TNULL: none).
    TUnk7F20C4B8(APlayerEntity *a_pPlayer, TFLOAT a_fScale);
    virtual ~TUnk7F20C4B8();
    // Recolours the arrow when the player's controller changes and hides it
    // when the player has none (4).
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Reads the number shown from TUnk80195D1C (0 with no controller).
    void UpdateCount(APlayerEntity *a_pPlayer);
    void SetPictureColour(TUINT32 a_uiColour);

    TUnk801956C0 *m_pFont;       // 0xB4
    TUnk7F20E4B0 *m_pUnkB8;      // 0xB8: the number
    TUnk7F20E260 *m_pUnkBC;      // 0xBC: the portrait
    TUnk7F20E260 *m_pUnkC0;      // 0xC0: the portrait again, offset
    TUnk7F20E260 *m_pUnkC4;      // 0xC4: the arrow
    T2GUIRectangle *m_pUnkC8;      // 0xC8: holds the pictures
    TINT m_iUnkCC;               // 0xCC: the number
    APlayerEntity *m_pPlayer;    // 0xD0
    TINT m_iUnkD4;               // 0xD4: the controller last seen
    TWCHAR m_awszUnkD8[0x20];    // 0xD8: the number's text
};

#endif
