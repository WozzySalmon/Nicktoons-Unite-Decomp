#ifndef GAME_TUNK7F1F31EC_H
#define GAME_TUNK7F1F31EC_H

#include "game/AShieldEffect.h"

// One of the small shield effects allocated in threes by the shields
// (AShieldDoomsday's constructor). Its constructor and destructor are a
// source file of their own, src/game/Unk7F1F31EC.cpp (no <new>, so no
// "bad_alloc" in its .rodata), just before game/AShieldCrockerValve.cpp.
class TUnk7F1F31EC : public AShieldEffect {
public:
    TUnk7F1F31EC();
    virtual ~TUnk7F1F31EC();

    // The shields allocate 0x40 bytes for this effect; the last eight are
    // never read by its constructor or destructor.
    TUINT8 m_aUnk38[0x8]; // 0x38..0x3F
};

#endif
