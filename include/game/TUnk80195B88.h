#ifndef GAME_TUNK80195B88_H
#define GAME_TUNK80195B88_H

#include "toshi/Defines.h"

// The object pointed to by lbl_80195B88 (a pointer in .sdata). AZombieBase's
// functions read its floats at 0 and 4; this unit reads the one at 0x14.
// Its class is unknown, so it is named after the pointer.
class TUnk80195B88 {
public:
    TUINT8 m_aUnk00[0x14]; // 0x0..0x13
    TFLOAT m_fUnk14;       // 0x14

    static TUnk80195B88 *ms_pSingleton __asm__("lbl_80195B88");
};

#endif
