#ifndef GAME_APICKUPPOWER_H
#define GAME_APICKUPPOWER_H

#include "game/APickupSmall.h"

// A small power pickup (0x250 bytes, the same size as APickupSmall). Its
// constructor passes the "powerupsmall" model and rays to APickupSmall and
// sets the APickup2 word at 0x15C to 3. Slot 73 returns 10. The inline
// destructor is emitted in this unit, after the static initialiser.
class APickupPower : public APickupSmall {
    TDECLARE_CLASS();

public:
    APickupPower();
    virtual ~APickupPower() {}

    virtual TINT GetAmount(); // slot 73, pure in APickup2
};

#endif
