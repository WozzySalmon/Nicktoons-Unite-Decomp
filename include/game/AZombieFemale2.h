#ifndef GAME_AZOMBIEFEMALE2_H
#define GAME_AZOMBIEFEMALE2_H

#include "game/AZombieBase.h"

// A female zombie variant (0x340 bytes, like AZombieBase, with no data of its
// own). The constructor and the class registration are in
// src/game/AZombieFemale2.cpp; the destructor is inline, so its code is
// emitted after the static initialiser in that unit.
class AZombieFemale2 : public AZombieBase {
    TDECLARE_CLASS();

public:
    AZombieFemale2();
    virtual ~AZombieFemale2() {}
};

#endif
