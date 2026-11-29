#ifndef GAME_TUNK7F2342E4_H
#define GAME_TUNK7F2342E4_H

#include "toshi/Defines.h"

// A particle test embedded at AParticleEmitterType+0xD0 (its address is the
// first function's). Its two functions are in game/Unk7F231408.cpp, which is
// still the original's code; only the particle emitters call them.
class TUnk7F2342E4 {
public:
    TBOOL Unk7F2342E4() __asm__("fn_7F2342E4");
    TINT Unk7F23437C() __asm__("fn_7F23437C");

    // Only the embedded object's address is known; the emitters read no
    // fields of it. 0xC bytes, up to AParticleEmitterType+0xDC.
    TUINT8 m_aUnk00[0xC];
};

#endif
