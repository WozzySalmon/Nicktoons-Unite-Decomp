#ifndef GAME_AJELLYFISH_HARVESTERBOTTOM_H
#define GAME_AJELLYFISH_HARVESTERBOTTOM_H

#include "game/ANTWorldEntityAnimated.h"

// The bottom part of the jellyfish harvester (0x160 bytes). The code is in
// src/game/AJellyFishHarvesterBottom.cpp.
class AJellyFishHarvesterBottom : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AJellyFishHarvesterBottom();
    virtual ~AJellyFishHarvesterBottom();

    // Calls the entity's slot 18 with 1 when a_iUnk is 1, 0 otherwise.
    void Show(TINT a_iUnk);

    ANTWorldEntity *m_pHarvester; // 0x150: the harvester owner (AJellyFishHarvester::AJellyFishHarvester)
    TUINT8 m_aUnk154[0xC]; // 0x154..0x15F

    // Stand-in for an unused inline function: the original's .rodata holds an
    // empty string and padding before "jellyfishharvesterbase" (as in
    // AActorCarl), but no code of this unit uses it.
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AJellyFishHarvesterBottom::UnkStripped() { return ""; }

#endif
