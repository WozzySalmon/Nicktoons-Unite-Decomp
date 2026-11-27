#ifndef TOSHI_TRANDOM_H
#define TOSHI_TRANDOM_H

#include "toshi/Defines.h"

// Toshi's random number generator (ISAAC in OpenBarnyard). 0x94 bytes here;
// the constructor (fn_7F295128) seeds it from a timer. Not decompiled yet.
class TRandom {
public:
    TRandom(); // __7TRandom (fn_7F295128)

    TUINT m_unk00[0x94 / 4];
};

#endif
