#ifndef GAME_TUNK80195AE0_H
#define GAME_TUNK80195AE0_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_80195AE0; its own unit is
// still the original's code. AFlyThroughState sets it to 1 on insertion and 0 on removal.
class TUnk80195AE0 {
public:
    void Unk7F0C47C0(TINT a_iValue) __asm__("fn_7F0C47C0");

    static TUnk80195AE0 *ms_pSingleton __asm__("lbl_80195AE0");
};

#endif
