#ifndef GAME_TUNK80195D30_H
#define GAME_TUNK80195D30_H

#include "toshi/Defines.h"

// The effects manager in lbl_80195D30 (code in game/Unk7F1D8960.cpp). It has
// no data: its constructor makes the ten effect managers (particles, glows,
// shields, crystals, water, rats ...), each of which keeps itself in its own
// singleton pointer, and its update and shutdown pass on to them.
class TUnk80195D30 {
public:
    TUnk80195D30();
    ~TUnk80195D30();
    void UpdateManagers(TFLOAT a_fDeltaTime);
    // Called every frame the managers draw (it doesn't use the object).
    void UpdateManagerBillboards();

    static TUnk80195D30 *ms_pSingleton __asm__("lbl_80195D30");
};

#endif
