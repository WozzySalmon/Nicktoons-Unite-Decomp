#ifndef GAME_TUNK7F14A874_H
#define GAME_TUNK7F14A874_H

#include "toshi/Defines.h"
#include "game/TUnkSingletonBase.h"

class ANTWorldEntity;

// The nine counts are another unit's .rodata table (see notes.md).
extern const TINT lbl_8007FB74[9];

// The singleton at lbl_80195BD0: it owns the array of the six pickups a
// power pickup can turn into. The functions that build and use it are static
// functions in game/APickupUnlimitedPower.cpp; those the code cannot name
// keep their addresses.
class TUnk7F14A874 : public TUnkSingletonBaseD<TUnk7F14A874> {
public:
    TUnk7F14A874();
    ~TUnk7F14A874();
    void CreatePickups();
    void DestroyPickups();
    ANTWorldEntity *TakePickup(TINT a_iUnk);
    ANTWorldEntity **m_apPickups; // 0x4
    TINT m_iCount;                // 0x8

    static TUnk7F14A874 *ms_pSingleton __asm__("lbl_80195BD0");
};

#endif
