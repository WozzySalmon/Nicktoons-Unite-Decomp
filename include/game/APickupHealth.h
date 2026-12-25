#ifndef GAME_APICKUPHEALTH_H
#define GAME_APICKUPHEALTH_H

#include "game/APickupSmall.h"

// A small health pickup (0x250 bytes, same size as APickupSmall). It adds one
// virtual override, GetAmount, which returns 10. The code is in
// src/game/APickupHealth.cpp.
class APickupHealth : public APickupSmall {
    TDECLARE_CLASS();

public:
    APickupHealth();

    virtual TINT GetAmount(); // slot 73, pure in APickup2
};

#endif
