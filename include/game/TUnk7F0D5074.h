#ifndef GAME_TUNK7F0D5074_H
#define GAME_TUNK7F0D5074_H

#include "game/TUnk7F14E150.h"
#include "toshi/Defines.h"

// The array at 0x230: Unk7F0D5074 returns the count at 0x8 and the entries
// start at the pointer at 0x10. Its code is in src/game/AJellyFish.cpp.
class TUnk7F0D5074 {
public:
    TINT Unk7F0D5074(); // returns m_iNumElements

    TUINT8 m_aUnk00[0x8];      // 0x00
    TINT m_iNumElements;       // 0x08
    TUINT8 m_aUnk0C[0x4];      // 0x0C
    TUnk7F14E150 *m_pEntries;  // 0x10
    TUINT8 m_aUnk14[0x1C];     // 0x14
};

#endif
