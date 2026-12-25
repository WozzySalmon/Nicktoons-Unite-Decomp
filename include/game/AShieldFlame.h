#ifndef GAME_ASHIELDFLAME_H
#define GAME_ASHIELDFLAME_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"

class AModelInstance;

// A 0xC-byte holder of a model (0), a float (4) and a bone index (8): the
// walker shield's flame (game/AShieldFlame.cpp). AWalkerShield has three.
class AShieldFlame {
public:
    AShieldFlame();
    ~AShieldFlame();
    void Set(TINT a_iIndex, TFLOAT a_fValue);
    void SetVisible(TINT a_iVisible);
    void SetMatrix(const TMatrix44 &a_rMatrix);
    void UpdateRipple(TFLOAT a_fFirst, TFLOAT a_fSecond);
    void SetPosition(const TVector4 &a_rPosition);

    TRef<AModelInstance> m_pModel; // 0x0
    TFLOAT m_fValue;          // 0x4
    TINT m_iIndex;            // 0x8
};

#endif
