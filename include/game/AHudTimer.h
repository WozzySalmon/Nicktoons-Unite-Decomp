#ifndef GAME_AHUDTIMER_H
#define GAME_AHUDTIMER_H

#include "game/T2GUIElement.h"

// The 0x68-byte object embedded in ASSeqState at 0xD0: a GUI element that
// owns the chapter title (fn_7F218D74) and a fading overlay. Its unit is
// still the original's code; the functions keep their addresses' names.
class T2GUITextBox;
class T2GUITextBox;
class AHudTimer : public T2GUIElement {
public:
    AHudTimer();
    // Slot 0 (fn_7F218CDC): releases the font and the text element.
    virtual ~AHudTimer();
    // Slot 3 (fn_7F218E94): draws nothing.
    virtual void Render();

    // Makes the text element (font "Rekord_16") and puts it in the middle.
    void CreateText(TFLOAT a_fScale);
    void ShowText(TINT a_iUnk1, TFLOAT a_fUnk, const TWCHAR *a_wszText);
    void UpdateTime(TFLOAT a_fDeltaTime);
    void ResetTime();

    TFLOAT m_fShownTime;      // 0x4C: time shown
    TFLOAT m_fDuration;      // 0x50: time to show (0: not showing)
    void *m_pFont;        // 0x54
    T2GUITextBox *m_pText; // 0x58
    // 0x5C bytes: its own functions never touch anything past m_pText (the
    // three words after it in ASSeqState belong to ASSeqState).
};

#endif
