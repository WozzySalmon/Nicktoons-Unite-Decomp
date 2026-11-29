#ifndef GAME_TUNK80195D60_H
#define GAME_TUNK80195D60_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The water-effect manager in lbl_80195D60 (game/Unk7F1E0AA8.cpp), still the
// original's code. Only the splash called by the projectiles is declared.
class TUnk80195D60 {
public:
    void Unk7F1E1590(const TVector4 &a_rPosition, const TVector4 &a_rNormal, TINT a_iUnk, TFLOAT a_fScale) __asm__("fn_7F1E1590");

    static TUnk80195D60 *ms_pSingleton __asm__("lbl_80195D60");
};

#endif
