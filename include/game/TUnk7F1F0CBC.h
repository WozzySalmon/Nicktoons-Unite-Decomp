#ifndef GAME_TUNK7F1F0CBC_H
#define GAME_TUNK7F1F0CBC_H

#include "game/AShieldEffect.h"

// The "fx_dpshieldimpact" effect (0x40 bytes allocated) the shields create
// with new. Its functions are in TUnk7F1F0CBC.cpp; the address name is
// used because no Toshi decomp has the class.
class TUnk7F1F0CBC : public AShieldEffect {
public:
    TUnk7F1F0CBC(TFLOAT a_fUnk);
    virtual ~TUnk7F1F0CBC(); // slot 0: fn_7F1F0D38

    TUINT8 m_aUnk38[0x8]; // 0x38..0x3F
};

#endif
