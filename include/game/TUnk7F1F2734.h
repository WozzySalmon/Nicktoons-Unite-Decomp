#ifndef GAME_TUNK7F1F2734_H
#define GAME_TUNK7F1F2734_H

#include "game/AShieldEffect.h"

// The invulnerability-shield impact effect (0x40 bytes), allocated three
// times by AShieldInvulnerability's constructor. Its constructor and
// destructor are in src/game/Unk7F1F2734.cpp.
class TUnk7F1F2734 : public AShieldEffect {
public:
    TUnk7F1F2734();
    virtual ~TUnk7F1F2734();

    TUINT8 m_aUnk38[8]; // 0x38..0x3F, after AShieldEffect's vtable pointer
};

#endif
