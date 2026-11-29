#ifndef GAME_TUNK80195B34_H
#define GAME_TUNK80195B34_H

#include "toshi/Defines.h"

// The object whose pointer is at lbl_80195B34. Only the three floats read by
// fn_7F0DE790 are declared.
class TUnk80195B34 {
public:
    TUINT8 m_aUnk00[0x20]; // 0x0..0x1F
    TFLOAT m_fUnk20;       // 0x20
    TFLOAT m_fUnk24;       // 0x24
    TFLOAT m_fUnk28;       // 0x28

    static TUnk80195B34 *ms_pSingleton __asm__("lbl_80195B34");
};

#endif
