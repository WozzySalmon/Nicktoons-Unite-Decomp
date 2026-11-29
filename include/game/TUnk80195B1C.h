#ifndef GAME_TUNK80195B1C_H
#define GAME_TUNK80195B1C_H

#include "toshi/Defines.h"

// What ACalamitousSchedule reads through the sdata pointer at 0x80195B1C:
// a pointer at +0xC to an object whose float at +0x128 is the time limit
// for the 0xAF interrupt.
struct TUnk80195B1CObject {
    TUINT8 m_aUnk0[0x128]; // 0x00..0x127
    TFLOAT m_fUnk128;      // 0x128
};

struct TUnk80195B1C {
    TUINT8 m_aUnk0[0xC];       // 0x00..0x0B
    TUnk80195B1CObject *m_pUnkC; // 0x0C
};

extern TUnk80195B1C *g_pUnk80195B1C __asm__("lbl_80195B1C");

#endif
