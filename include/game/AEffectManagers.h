#ifndef GAME_AEFFECTMANAGERS_H
#define GAME_AEFFECTMANAGERS_H

#include "toshi/Defines.h"

// The effects manager in g_pEffectManagers (code in game/AEffectManagers.cpp). It has
// no data: its constructor makes the ten effect managers (particles, glows,
// shields, crystals, water, rats ...), each of which keeps itself in its own
// singleton pointer, and its update and shutdown pass on to them.
class AEffectManagers {
public:
    AEffectManagers();
    ~AEffectManagers();
    void UpdateManagers(TFLOAT a_fDeltaTime);
    // Called every frame the managers draw (it doesn't use the object).
    void UpdateManagerBillboards();

    static AEffectManagers *ms_pSingleton __asm__("g_pEffectManagers");
};

#endif
