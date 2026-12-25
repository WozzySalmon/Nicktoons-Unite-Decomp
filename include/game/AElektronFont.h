#ifndef GAME_AELEKTRONFONT_H
#define GAME_AELEKTRONFONT_H

#include "toshi/Defines.h"

// The two GUI fonts that have no header in main yet.
class AElektronFont {
public:
    static void *ms_pSingleton __asm__("g_pElektronFont");
};

class ADebugFont {
public:
    static void *ms_pSingleton __asm__("_10ADebugFont.ms_pSingleton");
};

#endif
