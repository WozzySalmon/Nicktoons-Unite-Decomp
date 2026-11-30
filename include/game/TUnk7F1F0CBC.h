#ifndef GAME_TUNK7F1F0CBC_H
#define GAME_TUNK7F1F0CBC_H

#include "game/TUnk7F1ED53C.h"

// The "fx_dpshieldimpact" effect (0x40 bytes allocated) the shields create
// with new. Its constructor is in the AShieldBob unit; the address name is
// used because no Toshi decomp has the class.
class TUnk7F1F0CBC : public TUnk7F1ED53C {
public:
    TUnk7F1F0CBC(TFLOAT a_fUnk);
    virtual ~TUnk7F1F0CBC(); // slot 0: fn_7F1F0D38

    TUINT8 m_aUnk38[0x8]; // 0x38..0x3F
};

#endif
