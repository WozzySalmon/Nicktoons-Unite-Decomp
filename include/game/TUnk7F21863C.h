#ifndef GAME_TUNK7F21863C_H
#define GAME_TUNK7F21863C_H

#include "game/TUnkGUIElement.h"

// The 0xDC-byte GUI element ASSeqState allocates for its letterbox/text
// overlay: its vtable pointer is at 0x48, like TUnkGUIElement's. Its unit is
// still the original's code; the functions keep their addresses' names.
class TUnk7F21863C : public TUnkGUIElement {
public:
    TUnk7F21863C() __asm__("fn_7F21863C");

    void Unk7F218894(const TWCHAR *a_wszText, TINT a_iUnk2) __asm__("fn_7F218894");
    void Unk7F218BB4(TINT a_iUnk) __asm__("fn_7F218BB4");

    TUINT8 m_aUnk4C[0x50];       // 0x4C..0x9B
    TUnkGUIElement *m_pUnk9C;  // 0x9C: the parent of the added text elements
    TUINT8 m_aUnkA0[0x20];     // 0xA0..0xBF
    TINT m_iUnkC0;             // 0xC0
    TFLOAT m_fUnkC4;       // 0xC4
    TUINT8 m_aUnkC8[0x14]; // to 0xDC
};

#endif
