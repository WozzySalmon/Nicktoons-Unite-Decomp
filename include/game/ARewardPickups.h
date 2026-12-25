#ifndef GAME_AREWARDPICKUPS_H
#define GAME_AREWARDPICKUPS_H

#include "toshi/Defines.h"
#include "game/TStaticSingleton.h"

class ANTWorldEntity;

// The nine counts are another unit's .rodata table (see notes.md).
extern const TINT g_aiPickupPoolSizes[9];

// The singleton at lbl_80195BD0: it owns the array of the six pickups a
// power pickup can turn into. The functions that build and use it are static
// functions in game/APickupUnlimitedPower.cpp; those the code cannot name
// keep their addresses.
class ARewardPickups : public TStaticSingletonCleared<ARewardPickups> {
public:
    ARewardPickups();
    ~ARewardPickups();
    void CreatePickups();
    void DestroyPickups();
    ANTWorldEntity *TakePickup(TINT a_iUnk);
    ANTWorldEntity **m_apPickups; // 0x4
    TINT m_iCount;                // 0x8

    static ARewardPickups *ms_pSingleton __asm__("_14ARewardPickups.ms_pSingleton");
};

#endif
