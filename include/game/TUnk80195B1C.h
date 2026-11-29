#ifndef GAME_TUNK80195B1C_H
#define GAME_TUNK80195B1C_H

#include "toshi/Defines.h"

// What the schedules read through the sdata pointer at 0x80195B1C: a
// pointer at +0xC to an object whose float at +0x128 is the time limit for
// ACalamitousSchedule's 0xAF interrupt (APlanktonSchedule's slot 19 reads
// the float at +0xF8).
struct TUnk80195B1CObject {
    TUINT8 m_aUnk0[0xF8];  // 0x00..0xF7
    TFLOAT m_fUnkF8;       // 0xF8
    TUINT8 m_aUnkFC[0x2C]; // 0xFC..0x127
    TFLOAT m_fUnk128;      // 0x128
};

struct TUnk80195B1C {
    TUINT8 m_aUnk0[0xC];       // 0x00..0x0B
    TUnk80195B1CObject *m_pUnkC; // 0x0C
};

extern TUnk80195B1C *g_pUnk80195B1C __asm__("lbl_80195B1C");

#endif
