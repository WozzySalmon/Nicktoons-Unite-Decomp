#ifndef GAME_ACREDITSLINE_H
#define GAME_ACREDITSLINE_H

#include "game/T2GUITextBox.h"

class AMenuFont;

// A line of text that scrolls up the screen (0x6C bytes, code in
// game/ACreditsLine.cpp); the credits use 20 of them.
class ACreditsLine : public T2GUITextBox {
public:
    ACreditsLine(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~ACreditsLine();
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Shows a_wszText in a_pFont and makes the line visible; a_fSpacing is
    // added to the font's height.
    void SetText(const TWCHAR *a_wszText, AMenuFont *a_pFont, TFLOAT a_fSpacing);
    // TTRUE once the line has risen far enough for the next one to start.
    TBOOL IsNextLineDue();

    TFLOAT m_fTopLimit; // 0x64: the line leaves the screen when it is this far above it
    TFLOAT m_fDistanceLeft; // 0x68: how far the line still is below the top of the screen
};

#endif
