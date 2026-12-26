#ifndef GAME_ADOOMSDAYSHIELDEFFECT_H
#define GAME_ADOOMSDAYSHIELDEFFECT_H

#include "game/AShieldEffect.h"

// One of the small shield effects allocated in threes by the shields
// (AShieldDoomsday's constructor). Its constructor and destructor are a
// source file of their own, src/game/ADoomsdayShieldEffect.cpp (no <new>, so no
// "bad_alloc" in its .rodata), just before game/AShieldCrockerValve.cpp.
class ADoomsdayShieldEffect : public AShieldEffect {
public:
    ADoomsdayShieldEffect();
    virtual ~ADoomsdayShieldEffect();
};

#endif
