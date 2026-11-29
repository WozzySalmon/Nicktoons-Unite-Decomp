#ifndef GAME_AZOMBIEFEMALE_H
#define GAME_AZOMBIEFEMALE_H

#include "game/AZombieBase.h"

// A female zombie (0x340 bytes, like AZombieBase, with no data of its own).
// The constructor and the class registration are in src/game/AZombieFemale.cpp;
// the destructor is inline, so its code is emitted after the static
// initialiser in that unit.
class AZombieFemale : public AZombieBase {
    TDECLARE_CLASS();

public:
    AZombieFemale();
    virtual ~AZombieFemale() {}
};

#endif
