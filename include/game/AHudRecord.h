#ifndef GAME_AHUDRECORD_H
#define GAME_AHUDRECORD_H

#include "toshi/Defines.h"

class T2GUIFont;

// The text and picture of a HUD bar (0x24 bytes), passed by value to
// APictureHudElement::SetHudRecord.
struct AHudRecord {
    const TWCHAR *m_wszText;  // 0x0
    const TCHAR *m_szPicture; // 0x4: a texture section name
    T2GUIFont *m_pFont;       // 0x8
    TINT m_iTextX;            // 0xC: the text's right edge
    TINT m_iTextY;            // 0x10
    TINT m_iShadowX;          // 0x14: the shadow's offset
    TINT m_iShadowY;          // 0x18
    TINT m_iPictureX;         // 0x1C
    TINT m_iPictureY;         // 0x20
};

#endif
