#ifndef GAME_AZOMBIEMALE_H
#define GAME_AZOMBIEMALE_H

#include "game/AZombieBase.h"

// A male zombie (0x340 bytes, like AZombieBase, with no data of its own).
// The constructor and the class registration are in src/game/AZombieMale.cpp;
// the destructor is inline, so its code is emitted after the static
// initialiser in that unit.
class AZombieMale : public AZombieBase {
    TDECLARE_CLASS();

public:
    AZombieMale();
    virtual ~AZombieMale() {}
};

#endif
