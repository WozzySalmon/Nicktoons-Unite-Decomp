#ifndef GAME_AOSCILLATINGVALUE_H
#define GAME_AOSCILLATINGVALUE_H

#include "toshi/Defines.h"

// A value pulled back and forth by a spring (0x18 bytes): the pulse of a
// glow, a charge or the question-mark prop. The code is in
// src/game/AOscillatingValue.cpp. Update advances it by a frame's time
// and leaves the current value at +8.
class AOscillatingValue {
public:
    AOscillatingValue();
    AOscillatingValue(TFLOAT a_fMin, TFLOAT a_fChangeAcc, TFLOAT a_fDuration);
    void Init(TFLOAT a_fMinMax, TFLOAT a_fChangeAcc, TFLOAT a_fDuration);
    void StartAtMaximum();
    void Update(TFLOAT a_fDelta);
    // Sets a mode (0 or 1) and the current value read through m_fValue.
    void StartAt(TINT a_iMode, TFLOAT a_fValue);
    // The current value (an inline read: the charged freeze ray keeps the
    // object's address from the Update call in a register).
    TFLOAT GetValue() const { return m_fValue; }

    TFLOAT m_fLimit;        // 0x0: the limit
    TFLOAT m_fPull;        // 0x4: the pull back
    TFLOAT m_fValue;        // 0x8: current value
    TFLOAT m_fSpeed;        // 0xC: its speed
    TFLOAT m_fStep;       // 0x10: the step
    TFLOAT m_fTimeLeft;       // 0x14: the time not used yet
};

#endif
