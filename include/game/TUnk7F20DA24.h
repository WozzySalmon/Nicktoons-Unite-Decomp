#ifndef GAME_TUNK7F20DA24_H
#define GAME_TUNK7F20DA24_H

#include "toshi/Defines.h"

// HUD sub-object used by TUnk7F01D9B8 (ctor fn_7F20DA24, vtable at 0x48).
class TUnk7F20DA24 {
public:
    TUnk7F20DA24() __asm__("fn_7F20DA24");

    void Unk7F20DC08(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F20DC08");

    TUINT8 m_aUnk00[0x20];         // 0x00..0x1F
    TUnk7F20DA24 *m_pUnk20;        // 0x20
    TUINT8 m_aUnk24[0x24];         // 0x24..0x47
    void *m_pUnk48;                // 0x48: vtable
    TINT m_iUnk4C;                 // 0x4C
    TINT m_iUnk50;                 // 0x50
    TFLOAT m_fUnk54;               // 0x54
    TINT m_iUnk58;                 // 0x58
    TINT m_iUnk5C;                 // 0x5C
};

#endif
