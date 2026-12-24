#ifndef GAME_ALEVELWORLDVIEW_H
#define GAME_ALEVELWORLDVIEW_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at g_pLevelWorld. Only its
// first word, used by ANickToonsWorldState's trigger cleanup, is known.
class ALevelWorldView {
public:
    TUINT8 m_aUnk00[8];
    TINT m_iUnk08; // 0x8
    TUINT8 m_aUnk0C[0x48];
    TINT m_iToxicWater; // 0x54: the water splashes make toxic ones when set

    static ALevelWorldView *ms_pSingleton __asm__("g_pLevelWorld");
};

#endif
