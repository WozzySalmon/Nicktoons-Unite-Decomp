#ifndef GAME_TUNK80196100_H
#define GAME_TUNK80196100_H

#include "toshi/Defines.h"

// The text table (the game's localised strings), in lbl_80196100. Its unit
// is not decompiled yet.
class TUnk80196100 {
public:
    // Returns string a_iString.
    TWCHAR *GetString(TINT a_iString) __asm__("fn_7F2AF660");
    // Copies string a_iString into a_wszBuffer and returns it (TNULL, with an
    // empty buffer, if there is no such string).
    TWCHAR *GetString(TWCHAR *a_wszBuffer, TINT a_iSize, TINT a_iString) __asm__("fn_7F2AF674");

    static TUnk80196100 *ms_pSingleton __asm__("lbl_80196100");
};

#endif
