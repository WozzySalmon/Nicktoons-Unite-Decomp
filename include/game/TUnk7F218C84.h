#ifndef GAME_TUNK7F218C84_H
#define GAME_TUNK7F218C84_H

#include "game/TUnkGUIElement.h"

// The 0x68-byte object embedded in ASSeqState at 0xD0: a GUI element that
// owns the chapter title (fn_7F218D74) and a fading overlay. Its unit is
// still the original's code; the functions keep their addresses' names.
class TUnk7F2AE940;
class TUnk7F2AE940;
class TUnk7F218C84 : public TUnkGUIElement {
public:
    TUnk7F218C84() __asm__("fn_7F218C84");
    // Slot 0 (fn_7F218CDC): releases the font and the text element.
    virtual ~TUnk7F218C84();
    // Slot 3 (fn_7F218E94): draws nothing.
    virtual void Render();

    // Makes the text element (font "Rekord_16") and puts it in the middle.
    void Unk7F218D74(TFLOAT a_fScale) __asm__("fn_7F218D74");
    void Unk7F218E2C(TINT a_iUnk1, TFLOAT a_fUnk, const TWCHAR *a_wszText) __asm__("fn_7F218E2C");
    void Unk7F218E44(TFLOAT a_fDeltaTime) __asm__("fn_7F218E44");
    void Unk7F218E98() __asm__("fn_7F218E98");

    TFLOAT m_fUnk4C;      // 0x4C: time shown
    TFLOAT m_fUnk50;      // 0x50: time to show (0: not showing)
    void *m_pFont;        // 0x54
    TUnk7F2AE940 *m_pText; // 0x58
    TINT m_iUnk5C;        // 0x5C: the sequence mode (0 or 1)
    TUnkGUIElement *m_pUnk60; // 0x60
    TUnkGUIElement *m_pUnk64; // 0x64
};

#endif
