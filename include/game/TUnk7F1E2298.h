#ifndef GAME_TUNK7F1E2298_H
#define GAME_TUNK7F1E2298_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The object constructed by fn_7F1E2298 (its unit is still the original's
// code). 0x44 bytes: two vectors at 0x20 and 0x30 and a float at 0x40 are
// reset by fn_7F1E2310.
class TUnk7F1E2298 {
public:
    TUnk7F1E2298(TFLOAT a_f0, TFLOAT a_f4, TFLOAT a_f8, TFLOAT a_fC) __asm__("fn_7F1E2298");

    // Sets the four values at 0 to 0x10 (the last as 1 / a_fD), then resets.
    void Unk7F1E22C8(TFLOAT a_f0, TFLOAT a_f4, TFLOAT a_fC, TFLOAT a_fD) __asm__("fn_7F1E22C8");
    void Unk7F1E2310() __asm__("fn_7F1E2310");
    void Unk7F1E2370(TFLOAT a_fDelta) __asm__("fn_7F1E2370");

    TFLOAT m_fUnk00;              // 0x00
    TFLOAT m_fUnk04;              // 0x04
    TFLOAT m_fUnk08;              // 0x08: m_fUnk04 squared
    TFLOAT m_fUnk0C;              // 0x0C
    TFLOAT m_fUnk10;              // 0x10: 1 / the fourth argument
    TUINT8 m_aUnk14[0xC];         // 0x14..0x1F
    TVector4 m_vUnk20;            // 0x20
    TVector4 m_vUnk30;            // 0x30
    TFLOAT m_fUnk40;              // 0x40
};

#endif
