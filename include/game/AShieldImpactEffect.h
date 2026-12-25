#ifndef GAME_ASHIELDIMPACTEFFECT_H
#define GAME_ASHIELDIMPACTEFFECT_H

#include "game/AShieldEffect.h"

// The "fx_dpshieldimpact" effect (0x40 bytes allocated) the shields create
// with new. Its functions are in AShieldImpactEffect.cpp.
class AShieldImpactEffect : public AShieldEffect {
public:
    AShieldImpactEffect(TFLOAT a_fRadius);
    virtual ~AShieldImpactEffect(); // slot 0

    TUINT8 m_aUnk38[0x8]; // 0x38..0x3F
};

#endif
