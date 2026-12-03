#ifndef GAME_TUNK7F2AE338_H
#define GAME_TUNK7F2AE338_H

#include "game/TUnkGUIElement.h"

// The GUI element made by fn_7F2AE338 (0x60 bytes). fn_7F2AE338 calls
// TUnkGUIElement's constructor (fn_7F2AC23C) and overwrites the vptr at 0x48,
// so this derives from TUnkGUIElement.
class TUnk7F2AE338 : public TUnkGUIElement {
public:
    TUnk7F2AE338() __asm__("fn_7F2AE338");
    void Unk7F2AE3F0(TINT a_iUnk) __asm__("fn_7F2AE3F0");
    void Unk7F1D6DC8();
    void Unk7F1D6ED8(TFLOAT *a_pfValue);

    TUnkGUIElement *m_pUnk4C; // 0x4C
    void *m_pUnk50;           // 0x50
    TFLOAT *m_pFloats54;      // 0x54
    TFLOAT *m_pFloats58;      // 0x58
    TINT m_iUnk5C;            // 0x5C
};

#endif
