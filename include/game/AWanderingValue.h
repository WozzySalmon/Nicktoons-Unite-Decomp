#ifndef GAME_AWANDERINGVALUE_H
#define GAME_AWANDERINGVALUE_H

#include "toshi/Defines.h"

// A value that wanders between -a_fUnk0 and +a_fUnk0 (0x1C bytes): every
// 1 / a_fRate seconds its speed (0x14) changes by +-a_fUnk8 (up at the low end,
// down at the high end, at random in between), capped at a_fUnk4; the value
// (0x10) follows the speed. The code is in game/APlacedParticle.cpp; the
// functions keep their addresses' names.
class AWanderingValue {
public:
    AWanderingValue(TFLOAT a_fLimit, TFLOAT a_fMaxSpeed, TFLOAT a_fStep, TFLOAT a_fRate);
    void Init(TFLOAT a_fLimit, TFLOAT a_fMaxSpeed, TFLOAT a_fStep, TFLOAT a_fRate);
    // Clears the value, the speed and the time.
    void Reset();
    void Update(TFLOAT a_fDeltaTime);

    TFLOAT m_fLimit; // 0x00: the limit of the value
    TFLOAT m_fMaxSpeed; // 0x04: the fastest speed
    TFLOAT m_fSpeedChange; // 0x08: how much the speed changes at each step
    TFLOAT m_fStepTime; // 0x0C: the time between two steps
    TFLOAT m_fValue; // 0x10: the value
    TFLOAT m_fSpeed; // 0x14: its speed
    TFLOAT m_fTimeSinceStep; // 0x18: the time since the last step
};

#endif
