#ifndef GAME_TUNK80195B4C_H
#define GAME_TUNK80195B4C_H

#include "toshi/Defines.h"

// The object the sdata pointer at 0x80195B4C points at. Goddard's schedule
// reads a pointer at +4 and then one of three floats in that second object,
// according to the enemy's state.
struct TUnk80195B4CFloats {
    TFLOAT m_afUnk0[3]; // 0x00..0x0B
};

struct TUnk80195B4C {
    TINT m_iUnk0;               // 0x00
    TUnk80195B4CFloats *m_pUnk4; // 0x04
};

extern TUnk80195B4C *g_pUnk80195B4C __asm__("lbl_80195B4C");

#endif
