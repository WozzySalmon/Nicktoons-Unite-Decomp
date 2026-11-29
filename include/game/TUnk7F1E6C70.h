#ifndef GAME_TUNK7F1E6C70_H
#define GAME_TUNK7F1E6C70_H

#include "toshi/Defines.h"

// The 0x20-byte value the question-mark prop holds at +0x1F0. Its unit,
// game/Unk7F1E69A4.cpp, is still the original's code; the functions keep
// their addresses' names. Unk7F1E6DA4 advances it by a frame's time and
// leaves the current value at +8.
class TUnk7F1E6C70 {
public:
    TUnk7F1E6C70(TFLOAT a_fMin, TFLOAT a_fChangeAcc, TFLOAT a_fDuration) __asm__("fn_7F1E6C70");
    void Unk7F1E6DA4(TFLOAT a_fDelta) __asm__("fn_7F1E6DA4");
    // Sets a mode (0 or 1) and the current value read through m_fUnk8.
    void Unk7F1E6D0C(TINT a_iMode, TFLOAT a_fValue) __asm__("fn_7F1E6D0C");

    TUINT8 m_aUnk00[0x8];  // 0x0
    TFLOAT m_fUnk8;        // 0x8: current value
    TUINT8 m_aUnk0C[0xC];  // 0xC..0x17
    TFLOAT m_fUnk18;       // 0x18: the first scale read by APickupDamageBoost
    TFLOAT m_fUnk1C;       // 0x1C: the second scale
};

#endif
