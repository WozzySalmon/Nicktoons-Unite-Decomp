#ifndef GAME_TUNK7F1E20F8_H
#define GAME_TUNK7F1E20F8_H

#include "toshi/Defines.h"

// A value that wanders between -a_fUnk0 and +a_fUnk0 (0x1C bytes): every
// 1 / a_fRate seconds its speed (0x14) changes by +-a_fUnk8 (up at the low end,
// down at the high end, at random in between), capped at a_fUnk4; the value
// (0x10) follows the speed. The code is in game/Unk7F1E1E94.cpp; the
// functions keep their addresses' names.
class TUnk7F1E20F8 {
public:
    TUnk7F1E20F8(TFLOAT a_fLimit, TFLOAT a_fMaxSpeed, TFLOAT a_fStep, TFLOAT a_fRate) __asm__("fn_7F1E20F8");
    void Unk7F1E2128(TFLOAT a_fLimit, TFLOAT a_fMaxSpeed, TFLOAT a_fStep, TFLOAT a_fRate) __asm__("fn_7F1E2128");
    // Clears the value, the speed and the time.
    void Unk7F1E2168() __asm__("fn_7F1E2168");
    void Unk7F1E2180(TFLOAT a_fDeltaTime) __asm__("fn_7F1E2180");

    TFLOAT m_fUnk00; // 0x00: the limit of the value
    TFLOAT m_fUnk04; // 0x04: the fastest speed
    TFLOAT m_fUnk08; // 0x08: how much the speed changes at each step
    TFLOAT m_fUnk0C; // 0x0C: the time between two steps
    TFLOAT m_fUnk10; // 0x10: the value
    TFLOAT m_fUnk14; // 0x14: its speed
    TFLOAT m_fUnk18; // 0x18: the time since the last step
};

#endif
