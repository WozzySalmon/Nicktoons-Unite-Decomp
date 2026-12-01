#ifndef GAME_TUNK7F1E3E68_H
#define GAME_TUNK7F1E3E68_H

#include "toshi/Defines.h"

class TUnk7F1E3E68 {
public:
    TUnk7F1E3E68() __asm__("fn_7F1E3E68");
    void Unk7F1E47F4(TFLOAT a_fDeltaTime) __asm__("fn_7F1E47F4");
    TBOOL Unk7F1E4E2C() __asm__("fn_7F1E4E2C");
    static void Unk7F1E4E6C(TFLOAT a_fDeltaTime) __asm__("fn_7F1E4E6C");

    TUINT8 m_aUnk00[0x60]; // 0x0..0x5F
};

#endif
