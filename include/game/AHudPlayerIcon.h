#ifndef GAME_AHUDPLAYERICON_H
#define GAME_AHUDPLAYERICON_H

#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"

class APlayerEntity;
class AMenuFont;

// A player's HUD icon (0x118 bytes, vtable _vt.14AHudPlayerIcon, code in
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

    AMenuFont *m_pFont;       // 0xB4
    AGUIFadingText *m_pNumber;      // 0xB8: the number
    AGUIFadingPicture *m_pPortrait;      // 0xBC: the portrait
    AGUIFadingPicture *m_pPortrait2;      // 0xC0: the portrait again, offset
    AGUIFadingPicture *m_pArrow;      // 0xC4: the arrow
    T2GUIRectangle *m_pHolder;      // 0xC8: holds the pictures
    TINT m_iNumber;               // 0xCC: the number
    APlayerEntity *m_pPlayer;    // 0xD0
    TINT m_iLastController;               // 0xD4: the controller last seen
    TWCHAR m_awszNumber[0x20];    // 0xD8: the number's text
};

#endif
