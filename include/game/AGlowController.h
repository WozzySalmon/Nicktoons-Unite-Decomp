#ifndef GAME_AGLOWCONTROLLER_H
#define GAME_AGLOWCONTROLLER_H

#include "toshi/Defines.h"

// The glow controller APropGlowStatic holds at 0x110 (0x18 bytes). AGlowController::Init
// and AGlowController::Update are called from the property setter and the update;
// AGlowController::AGlowController is its constructor, invoked by the member at
// APropGlowStatic+0x110.
class AGlowController {
public:
    AGlowController();
    void Init(TFLOAT a_fMinMax, TFLOAT a_fChangeAcc, TFLOAT a_fDuration);
    void Update(TFLOAT a_fDelta);

    TFLOAT m_fMinMax;  // 0x0
    TFLOAT m_fChangeAcceleration;  // 0x4
    TFLOAT m_fGlow;  // 0x8: current glow, read by the owner at 0x128
    TFLOAT m_fVelocity;  // 0xC
    TFLOAT m_fStepTime; // 0x10
    TFLOAT m_fTimeSinceStep; // 0x14
};

#endif
