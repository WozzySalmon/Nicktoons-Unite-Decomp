#ifndef GAME_APICKUPMEGAPOWER_H
#define GAME_APICKUPMEGAPOWER_H

#include "game/APickupMega.h"

// The 0x2E0-byte mega power pickup (an APickupMega). Its constructor passes
// 0x78, "powerupmega", "powerupmegaglow", (0.965, 0.369, 1, 1), the pooled
// string at g_strPowerupmegaorbits, "powerupmegarays" and 1.5, 0.15, 0.02 to
// APickupMega::APickupMega (APickupMega::APickupMega), then sets APickup2's m_uiUnk15C to
// 3. Slot 73, pure in APickup2, returns 50 here. The code is in
// src/game/APickupMegaPower.cpp.
class APickupMegaPower : public APickupMega {
    TDECLARE_CLASS();

public:
    APickupMegaPower();
    virtual ~APickupMegaPower() {}

    virtual TINT GetAmount(); // slot 73, pure in APickup2
};

#endif
