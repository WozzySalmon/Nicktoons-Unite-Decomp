#ifndef GAME_ASHIELDIMPACTEFFECT_H
#define GAME_ASHIELDIMPACTEFFECT_H

#include "game/AShieldEffect.h"

// The "fx_dpshieldimpact" effect (0x40 bytes allocated) the shields create
// with new. Its functions are in AShieldImpactEffect.cpp; the address name is
// used because no Toshi decomp has the class.
class AShieldImpactEffect : public AShieldEffect {
public:
    AShieldImpactEffect(TFLOAT a_fUnk);
    virtual ~AShieldImpactEffect(); // slot 0: fn_7F1F0D38

    TUINT8 m_aUnk38[0x8]; // 0x38..0x3F
};

#endif
