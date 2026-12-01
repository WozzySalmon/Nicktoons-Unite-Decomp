#ifndef GAME_TUNK7F202744_H
#define GAME_TUNK7F202744_H

#include "game/TUnkGUIElement.h"

class TUnk801956C0;

// A line of text that scrolls up the screen (0x6C bytes, code in
// game/Unk7F202744.cpp); the credits use 20 of them.
class TUnk7F202744 : public TUnkGUIElement {
public:
    TUnk7F202744(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F202744");

    // Shows a_wszText in a_pFont and makes the line visible; a_fSpacing is
    // added to the font's height.
    void SetText(const TWCHAR *a_wszText, TUnk801956C0 *a_pFont, TFLOAT a_fSpacing) __asm__("fn_7F2027D0");
    // TTRUE once the line has risen far enough for the next one to start.
    TBOOL Unk7F2029B8() __asm__("fn_7F2029B8");

    TUINT8 m_aUnk4C[0x6C - 0x4C];
};

#endif
