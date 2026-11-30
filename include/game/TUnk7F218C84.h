#ifndef GAME_TUNK7F218C84_H
#define GAME_TUNK7F218C84_H

#include "game/TUnkGUIElement.h"

// The 0x68-byte object embedded in ASSeqState at 0xD0: a GUI element that
// owns the chapter title (fn_7F218D74) and a fading overlay. Its unit is
// still the original's code; the functions keep their addresses' names.
class TUnk7F218C84 : public TUnkGUIElement {
public:
    TUnk7F218C84() __asm__("fn_7F218C84");

    void Unk7F218CDC(TINT a_iUnk) __asm__("fn_7F218CDC");
    void Unk7F218D74(TFLOAT a_fScale) __asm__("fn_7F218D74");
    void Unk7F218E2C(TINT a_iUnk1, TFLOAT a_fUnk, const TWCHAR *a_wszText) __asm__("fn_7F218E2C");
    void Unk7F218E44(TFLOAT a_fDeltaTime) __asm__("fn_7F218E44");
    void Unk7F218E98() __asm__("fn_7F218E98");

    TFLOAT m_fUnk4C;      // 0x4C
    TFLOAT m_fUnk50;      // 0x50
    TFLOAT m_fUnk54;      // 0x54
    TUINT8 m_aUnk58[0x4]; // 0x58..0x5B
    TINT m_iUnk5C;        // 0x5C: the sequence mode (0 or 1)
    TUnkGUIElement *m_pUnk60; // 0x60
    TUnkGUIElement *m_pUnk64; // 0x64
};

#endif
