#ifndef GAME_TUNK7F1E6C70_H
#define GAME_TUNK7F1E6C70_H

#include "toshi/Defines.h"

// The 0x18-byte value the question-mark prop holds at +0x1F0. Its unit,
// game/Unk7F1E6C70.cpp, is written; the functions keep
// their addresses' names. Unk7F1E6DA4 advances it by a frame's time and
// leaves the current value at +8.
class TUnk7F1E6C70 {
public:
    TUnk7F1E6C70(TFLOAT a_fMin, TFLOAT a_fChangeAcc, TFLOAT a_fDuration);
    // The setter TUnk7F1E6CA0 also has (the same function, fn_7F1E6CB4).
    void Unk7F1E6CB4(TFLOAT a_fMinMax, TFLOAT a_fChangeAcc, TFLOAT a_fDuration) __asm__("Unk7F1E6CB4__12TUnk7F1E6CA0fff");
    void Unk7F1E6CE4();
    void Unk7F1E6DA4(TFLOAT a_fDelta) __asm__("Unk7F1E6DA4__12TUnk7F1E6CA0f");
    // Sets a mode (0 or 1) and the current value read through m_fUnk8.
    void Unk7F1E6D0C(TINT a_iMode, TFLOAT a_fValue);
    // The current value (an inline read: the charged freeze ray keeps the
    // object's address from the Unk7F1E6DA4 call in a register).
    TFLOAT GetValue() const { return m_fUnk8; }

    TFLOAT m_fUnk0;        // 0x0: the limit
    TFLOAT m_fUnk4;        // 0x4: the pull back
    TFLOAT m_fUnk8;        // 0x8: current value
    TFLOAT m_fUnkC;        // 0xC: its speed
    TFLOAT m_fUnk10;       // 0x10: the step
    TFLOAT m_fUnk14;       // 0x14: the time not used yet
};

#endif
