#ifndef GAME_AKEYFRAMEDSPEED_H
#define GAME_AKEYFRAMEDSPEED_H

#pragma interface

#include "toshi/Defines.h"

// A value with a speed, driven through up to two keyframes (0x34 bytes):
// each keyframe accelerates the value until it passes the keyframe's target
// (within 0.01); when the direction changes the speed is cleared. The code
// is game/AKeyframedSpeed.cpp. As with AKeyframedValue, the destructor is inline:
// #pragma interface here and #pragma implementation in that unit give its
// vtable (_vt.15AKeyframedSpeed) and out-of-line copy.
class AKeyframedSpeed {
public:
    struct Key {
        TFLOAT m_fAccel;  // 0x0: change of the speed per second
        TFLOAT m_fTarget; // 0x4
        TBOOL m_bRising;  // 0x8: the target is not below the one before
    };

    AKeyframedSpeed(TFLOAT a_fStart, TFLOAT a_fStartSpeed);
    virtual ~AKeyframedSpeed() {}

    // Adds a keyframe.
    void AddKey(TFLOAT a_fAccel, TFLOAT a_fTarget);
    // Goes back to the start value and speed and the first keyframe.
    void Reset();
    // Advances the value by a_fDelta seconds.
    void Update(TFLOAT a_fDelta);
    // Always inlined; the out-of-line copy the vtable's unit emits was left
    // out by the original linker.
    TSTRIPPED Key *GetKey(TINT a_iIndex);
    // TTRUE once every keyframe has been reached. Inlined like GetKey.
    TSTRIPPED TBOOL IsFinished() const;
    TSTRIPPED TFLOAT GetValue() const;

    Key m_aKeys[2];       // 0x00
    TINT m_iNumKeys;      // 0x18
    TFLOAT m_fStart;      // 0x1C
    TFLOAT m_fStartSpeed; // 0x20
    TFLOAT m_fValue;      // 0x24: the current value
    TFLOAT m_fSpeed;      // 0x28
    TINT m_iCurrent;      // 0x2C: the current keyframe
};

inline AKeyframedSpeed::Key *AKeyframedSpeed::GetKey(TINT a_iIndex)
{
    return &m_aKeys[a_iIndex];
}

inline TBOOL AKeyframedSpeed::IsFinished() const
{
    return m_iNumKeys <= m_iCurrent;
}

inline TFLOAT AKeyframedSpeed::GetValue() const
{
    return m_fValue;
}

#endif
