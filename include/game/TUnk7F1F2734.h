#ifndef GAME_TUNK7F1F2734_H
#define GAME_TUNK7F1F2734_H

#include "game/TUnk7F1ED53C.h"

// The invulnerability-shield impact effect (0x40 bytes), allocated three
// times by AShieldInvulnerability's constructor. Its constructor and
// destructor are the first two functions of game/AShieldInvulnerability.cpp.
class TUnk7F1F2734 : public TUnk7F1ED53C {
public:
    TUnk7F1F2734();
    virtual ~TUnk7F1F2734();

    TUINT8 m_aUnk38[8]; // 0x38..0x3F, after TUnk7F1ED53C's vtable pointer
};

#endif
