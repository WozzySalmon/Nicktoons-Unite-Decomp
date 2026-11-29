#ifndef GAME_TUNK80195B58_H
#define GAME_TUNK80195B58_H

#include "toshi/Defines.h"

// The object the sdata pointer at 0x80195B58 points at. MiniFleabot's
// schedule reads the timing floats in the object it points to (the
// "data/Enemies/MiniFleabotData.trb" table).
struct TUnk80195B58Data {
    TUINT8 m_aUnk0[0xC]; // 0x00..0x0B
    TFLOAT m_fUnkC;      // 0x0C
    TFLOAT m_fUnk10;     // 0x10
    TFLOAT m_fUnk14;     // 0x14
    TFLOAT m_fUnk18;     // 0x18
    TFLOAT m_fUnk1C;     // 0x1C
    TFLOAT m_fUnk20;     // 0x20
};

struct TUnk80195B58 {
    TUnk80195B58Data *m_pUnk0; // 0x00
};

extern TUnk80195B58 *g_pUnk80195B58 __asm__("lbl_80195B58");

#endif
