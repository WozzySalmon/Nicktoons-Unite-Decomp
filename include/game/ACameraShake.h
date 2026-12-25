#ifndef GAME_ACAMERASHAKE_H
#define GAME_ACAMERASHAKE_H

#include "toshi/TVector4.h"

// A timed value the camera controller (ACameraController) keeps in a list of ten:
// it eases from a start value to zero over a duration (mode 1: linearly,
// mode 2: squared). Its two functions are the first in game/ACameraController.cpp.
class ACameraShake {
public:
    void Init(const TVector4 &a_rcVec, TFLOAT a_fStart, TFLOAT a_fDuration, TINT a_iMode, TFLOAT a_fNearDistance, TFLOAT a_fFarDistance);
    // Adds the frame time and sets m_fValue; returns 0 when the time is up.
    TBOOL Update(TFLOAT a_fDeltaTime);

    TVector4 m_vPosition;   // 0x00
    TFLOAT m_fStart;     // 0x10
    TFLOAT m_fNearDistance;     // 0x14
    TFLOAT m_fFarDistance;     // 0x18
    TFLOAT m_fDurationSq;     // 0x1C: m_fFarDistance squared
    TFLOAT m_fDuration;  // 0x20
    TINT m_iMode;        // 0x24
    TFLOAT m_fValue;     // 0x28
    TFLOAT m_fTime;      // 0x2C
    ACameraShake() {}
};

#endif
