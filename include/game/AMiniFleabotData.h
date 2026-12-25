#ifndef GAME_AMINIFLEABOTDATA_H
#define GAME_AMINIFLEABOTDATA_H

#include "toshi/Defines.h"

// The object the sdata pointer at 0x80195B58 points at. MiniFleabot's
// schedule reads the timing floats in the object it points to (the
// "data/Enemies/MiniFleabotData.trb" table).
struct TUnk80195B58Data {
    union { // 0x00: AMiniFleabotBehaviour's slot 29 returns the float;
        TFLOAT m_fUnk0; // AMiniFleabot's constructor reads it as an integer
        TINT m_iUnk0;
    };
    TFLOAT m_fUnk4; // 0x04: minimum target distance for its slot 14
    TFLOAT m_fUnk8; // 0x08: maximum target distance for its slot 14
    TFLOAT m_fUnkC;      // 0x0C
    TFLOAT m_fUnk10;     // 0x10
    TFLOAT m_fUnk14;     // 0x14
    TFLOAT m_fUnk18;     // 0x18
    TFLOAT m_fUnk1C;     // 0x1C
    TFLOAT m_fUnk20;     // 0x20
};

struct AMiniFleabotData {
    TUnk80195B58Data *m_pTuning; // 0x00
    TUnk80195B58Data *m_pRanges; // 0x04: the table AMiniFleabotBehaviour reads
};

extern AMiniFleabotData *g_pMiniFleabotData __asm__("g_pMiniFleabotData");

#endif
