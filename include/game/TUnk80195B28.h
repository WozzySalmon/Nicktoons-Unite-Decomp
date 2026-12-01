#ifndef GAME_TUNK80195B28_H
#define GAME_TUNK80195B28_H

#include "toshi/Defines.h"

// The object whose pointer is at lbl_80195B28 (a pooled table of movement
// offsets, to judge by the neighbouring unit fn_7F0DA1E4). Only the fields
// read here are declared.
class TUnk80195B28Inner {
public:
    TFLOAT m_fUnk0;       // 0x0
    TFLOAT m_fUnk4;       // 0x4
    TFLOAT m_fUnk8;       // 0x8
    // AGoddardISDBehaviour's slot 14 reads the float at 0xC here.
    TFLOAT m_fUnkC;       // 0xC
    TFLOAT m_fUnk10;       // 0x10
    TFLOAT m_fUnk14;       // 0x14
    TFLOAT m_fUnk18;       // 0x18
    TFLOAT m_fUnk1C;       // 0x1C
    TFLOAT m_fUnk20;       // 0x20
    TUINT8 m_aUnk24[0x8];  // 0x24..0x2B
    TFLOAT m_fUnk2C;      // 0x2C
    TFLOAT m_fUnk30;      // 0x30
};

class TUnk80195B28 {
public:
    TUnk80195B28Inner *m_pUnk0; // 0x0
    TUnk80195B28Inner *m_pUnk4; // 0x4
    TUINT8 m_aUnk8[0x4];        // 0x8..0xB
    TFLOAT m_fUnkC;             // 0xC

    static TUnk80195B28 *ms_pSingleton __asm__("lbl_80195B28");
};

#endif
