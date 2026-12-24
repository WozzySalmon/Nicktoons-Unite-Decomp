#ifndef GAME_AHUDPLAYERICON_H
#define GAME_AHUDPLAYERICON_H

#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"

class APlayerEntity;
class TUnk801956C0;

// A player's HUD icon (0x118 bytes, vtable lbl_800A3C08, code in
// game/AHudPlayerIcon.cpp): the player's character portrait twice, a
// "SelectArrow" picture in the controller's colour and a number text.
class AHudPlayerIcon : public AGUIFader {
public:
    // The icon of a_pPlayer (TNULL: none).
    AHudPlayerIcon(APlayerEntity *a_pPlayer, TFLOAT a_fScale);
    virtual ~AHudPlayerIcon();
    // Recolours the arrow when the player's controller changes and hides it
    // when the player has none (4).
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Reads the number shown from ATokenManager (0 with no controller).
    void UpdateCount(APlayerEntity *a_pPlayer);
    void SetPictureColour(TUINT32 a_uiColour);

    TUnk801956C0 *m_pFont;       // 0xB4
    AGUIFadingText *m_pUnkB8;      // 0xB8: the number
    AGUIFadingPicture *m_pUnkBC;      // 0xBC: the portrait
    AGUIFadingPicture *m_pUnkC0;      // 0xC0: the portrait again, offset
    AGUIFadingPicture *m_pUnkC4;      // 0xC4: the arrow
    T2GUIRectangle *m_pUnkC8;      // 0xC8: holds the pictures
    TINT m_iUnkCC;               // 0xCC: the number
    APlayerEntity *m_pPlayer;    // 0xD0
    TINT m_iUnkD4;               // 0xD4: the controller last seen
    TWCHAR m_awszUnkD8[0x20];    // 0xD8: the number's text
};

#endif
