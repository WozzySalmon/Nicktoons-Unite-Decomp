#ifndef GAME_AHUDTIMER_H
#define GAME_AHUDTIMER_H

#include "game/T2GUIElement.h"

class T2GUIFont;

// The 0x68-byte object embedded in ASSeqState at 0xD0: a GUI element that owns
// the chapter title (AHudTimer::CreateText) and a fading overlay.
class T2GUITextBox;
class T2GUITextBox;
class AHudTimer : public T2GUIElement {
public:
    AHudTimer();
    // Slot 0: releases the font and the text element.
    virtual ~AHudTimer();
    // Slot 3: draws nothing.
    virtual void Render();

    // Makes the text element (font "Rekord_16") and puts it in the middle.
    void CreateText(TFLOAT a_fScale);
    void ShowText(TINT a_iUnk1, TFLOAT a_fUnk, const TWCHAR *a_wszText);
    void UpdateTime(TFLOAT a_fDeltaTime);
    void ResetTime();

    TFLOAT m_fShownTime;      // 0x4C: time shown
    TFLOAT m_fDuration;      // 0x50: time to show (0: not showing)
    T2GUIFont *m_pFont;        // 0x54
    T2GUITextBox *m_pText; // 0x58
    // 0x5C bytes: its own functions never touch anything past m_pText (the
    // three words after it in ASSeqState belong to ASSeqState).
};

#endif
