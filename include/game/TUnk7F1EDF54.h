#ifndef GAME_TUNK7F1EDF54_H
#define GAME_TUNK7F1EDF54_H

#include "game/AShieldEffect.h"

// Jimmy's shield-impact effect (0x40 bytes), one of the three allocated by
// AShieldJimmy's constructor. Its vtable is lbl_8009D0E0. The eight bytes
// after the base make it the size the constructor's operator new allocates.
class TUnk7F1EDF54 : public AShieldEffect {
public:
    TUnk7F1EDF54();
    virtual ~TUnk7F1EDF54(); // slot 0: fn_7F1EDFC8

    TUINT8 m_aUnk38[0x8]; // 0x38..0x3F
};

#endif
