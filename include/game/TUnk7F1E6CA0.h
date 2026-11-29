#ifndef GAME_TUNK7F1E6CA0_H
#define GAME_TUNK7F1E6CA0_H

#include "toshi/Defines.h"

// The glow controller APropGlowStatic holds at 0x110 (0x18 bytes). Its
// functions keep their addresses' names; fn_7F1E6CB4 and fn_7F1E6DA4 are
// called from the property setter and the update; fn_7F1E6CA0 is its
// constructor, invoked by the member at APropGlowStatic+0x110.
class TUnk7F1E6CA0 {
public:
    TUnk7F1E6CA0() __asm__("fn_7F1E6CA0");
    void Unk7F1E6CB4(TFLOAT a_fMinMax, TFLOAT a_fChangeAcc, TFLOAT a_fDuration) __asm__("fn_7F1E6CB4");
    void Unk7F1E6DA4(TFLOAT a_fDelta) __asm__("fn_7F1E6DA4");

    TFLOAT m_fUnk0;  // 0x0
    TFLOAT m_fUnk4;  // 0x4
    TFLOAT m_fUnk8;  // 0x8: current glow, read by the owner at 0x128
    TFLOAT m_fUnkC;  // 0xC
    TFLOAT m_fUnk10; // 0x10
    TFLOAT m_fUnk14; // 0x14
};

#endif
