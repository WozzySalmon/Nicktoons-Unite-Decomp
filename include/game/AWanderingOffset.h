#ifndef GAME_AWANDERINGOFFSET_H
#define GAME_AWANDERINGOFFSET_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The object constructed by fn_7F1E2298 (its unit is still the original's
// code). 0x44 bytes: two vectors at 0x20 and 0x30 and a float at 0x40 are
// reset by fn_7F1E2310.
class AWanderingOffset {
public:
    AWanderingOffset(TFLOAT a_f0, TFLOAT a_f4, TFLOAT a_f8, TFLOAT a_fC);

    // Sets the four values at 0 to 0x10 (the last as 1 / a_fD), then resets.
    void Init(TFLOAT a_f0, TFLOAT a_f4, TFLOAT a_fC, TFLOAT a_fD);
    void Reset();
    void Update(TFLOAT a_fDelta);

    TFLOAT m_fRange;              // 0x00
    TFLOAT m_fMaxSpeed;              // 0x04
    TFLOAT m_fMaxSpeedSq;              // 0x08: m_fMaxSpeed squared
    TFLOAT m_fPushStrength;              // 0x0C
    TFLOAT m_fStepTime;              // 0x10: 1 / the fourth argument
    TUINT8 m_aUnk14[0xC];         // 0x14..0x1F
    TVector4 m_vOffset;            // 0x20
    TVector4 m_vVelocity;            // 0x30
    TFLOAT m_fTimeSinceStep;              // 0x40
};

#endif
