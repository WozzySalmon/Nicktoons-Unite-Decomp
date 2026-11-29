#ifndef GAME_TUNK7F1F31EC_H
#define GAME_TUNK7F1F31EC_H

#include "game/TUnk7F1ED53C.h"

// One of the small shield effects allocated in threes by the shields
// (AShieldDoomsday's constructor). Its constructor and destructor are a
// source file of their own, src/game/Unk7F1F31EC.cpp (no <new>, so no
// "bad_alloc" in its .rodata), just before game/AShieldCrockerValve.cpp.
class TUnk7F1F31EC : public TUnk7F1ED53C {
public:
    TUnk7F1F31EC();
    virtual ~TUnk7F1F31EC();
};

#endif
