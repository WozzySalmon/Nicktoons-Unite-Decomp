#ifndef GAME_APICKUPMEGAHEALTH_H
#define GAME_APICKUPMEGAHEALTH_H

#include "game/APickupMega.h"

// A mega health pickup (0x2E0 bytes, the same size as APickupMega). Its
// constructor passes 0x77, "healthmega", "healthmegaglow", (0.84, 1, 0, 0),
// the pooled string at g_strHealthmegaorbits, "healthmegarays" and 1.5, 0.15, 0.02 to
// APickupMega::APickupMega (APickupMega::APickupMega), then sets APickup2's m_uiUnk15C
// to 4. Slot 73, pure in APickup2, returns 50 here. The code is in
// src/game/APickupMegaHealth.cpp.
class APickupMegaHealth : public APickupMega {
    TDECLARE_CLASS();

public:
    APickupMegaHealth();
    virtual ~APickupMegaHealth() {}

    virtual TINT GetAmount(); // slot 73, pure in APickup2
};

#endif
