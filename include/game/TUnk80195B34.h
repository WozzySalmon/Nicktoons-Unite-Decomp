#ifndef GAME_TUNK80195B34_H
#define GAME_TUNK80195B34_H

#include "toshi/Defines.h"

// The object whose pointer is at lbl_80195B34. Only the three floats read by
// fn_7F0DE790 are declared.
class TUnk80195B34 {
public:
    TUINT8 m_aUnk00[0xC]; // 0x0..0xB
    TFLOAT m_fUnk0C;      // 0x0C
    TFLOAT m_fUnk10;      // 0x10
    TFLOAT m_fUnk14;      // 0x14
    TUINT8 m_aUnk18[4];   // 0x18..0x1B
    TFLOAT m_fUnk1C;      // 0x1C
    TFLOAT m_fUnk20;       // 0x20
    TFLOAT m_fUnk24;       // 0x24
    TFLOAT m_fUnk28;       // 0x28

    static TUnk80195B34 *ms_pSingleton __asm__("lbl_80195B34");
};

#endif
