#ifndef GAME_TUNK80195B40_H
#define GAME_TUNK80195B40_H

#include "toshi/Defines.h"

// Placeholder for the global object behind lbl_80195B40. The ghost-rat
// schedule copies its float at +0x10 into its own timer, passes +0x14 to
// its behaviour, and interpolates between +0x1C and +0x20.
struct TUnk80195B40 {
    TINT m_iUnk0;          // 0x00: copied to the rat's 0x17C and 0x190
    TFLOAT m_fUnk4;        // 0x04
    TFLOAT m_fUnk8;        // 0x08
    TFLOAT m_fUnkC;        // 0x0C: initial chase timer
    TFLOAT m_fUnk10;       // 0x10
    TFLOAT m_fUnk14;       // 0x14
    TFLOAT m_fUnk18;       // 0x18
    TFLOAT m_fUnk1C;       // 0x1C
    TFLOAT m_fUnk20;       // 0x20
};

extern TUnk80195B40 *g_pUnk80195B40 __asm__("lbl_80195B40");

#endif
