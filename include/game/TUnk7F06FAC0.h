#ifndef GAME_TUNK7F06FAC0_H
#define GAME_TUNK7F06FAC0_H

#include "toshi/TVector4.h"

// A timed value the camera controller (TUnk80195960) keeps in a list of ten:
// it eases from a start value to zero over a duration (mode 1: linearly,
// mode 2: squared). Its two functions are the first in game/Unk7F06FAC0.cpp.
class TUnk7F06FAC0 {
public:
    void Unk7F06FAC0(const TVector4 &a_rcVec, TFLOAT a_fStart, TFLOAT a_fDuration, TINT a_iMode, TFLOAT a_fUnk14, TFLOAT a_fUnk18) __asm__("fn_7F06FAC0");
    // Adds the frame time and sets m_fValue; returns 0 when the time is up.
    TBOOL Unk7F06FB10(TFLOAT a_fDeltaTime) __asm__("fn_7F06FB10");

    TVector4 m_vUnk00;   // 0x00
    TFLOAT m_fStart;     // 0x10
    TFLOAT m_fUnk14;     // 0x14
    TFLOAT m_fUnk18;     // 0x18
    TFLOAT m_fUnk1C;     // 0x1C: m_fUnk18 squared
    TFLOAT m_fDuration;  // 0x20
    TINT m_iMode;        // 0x24
    TFLOAT m_fValue;     // 0x28
    TFLOAT m_fTime;      // 0x2C
    TUnk7F06FAC0() {}
};

#endif
