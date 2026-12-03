#ifndef GAME_TUNK7F202744_H
#define GAME_TUNK7F202744_H

#include "game/TUnk7F2AE940.h"

class TUnk801956C0;

// A line of text that scrolls up the screen (0x6C bytes, code in
// game/Unk7F202744.cpp); the credits use 20 of them.
class TUnk7F202744 : public TUnk7F2AE940 {
public:
    TUnk7F202744(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F202744");
    virtual ~TUnk7F202744();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F2028F8");

    // Shows a_wszText in a_pFont and makes the line visible; a_fSpacing is
    // added to the font's height.
    void SetText(const TWCHAR *a_wszText, TUnk801956C0 *a_pFont, TFLOAT a_fSpacing) __asm__("fn_7F2027D0");
    // TTRUE once the line has risen far enough for the next one to start.
    TBOOL Unk7F2029B8() __asm__("fn_7F2029B8");

    TFLOAT m_fUnk64; // 0x64: the line leaves the screen when it is this far above it
    TFLOAT m_fUnk68; // 0x68: how far the line still is below the top of the screen
};

#endif
