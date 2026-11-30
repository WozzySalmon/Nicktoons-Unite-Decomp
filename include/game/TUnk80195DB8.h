#ifndef GAME_TUNK80195DB8_H
#define GAME_TUNK80195DB8_H

#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class TPString8;

// The object whose pointer is at lbl_80195DB8. Its unit is still the
// original's code, so its effect-creating function keeps its address's name.
// Both APropCrockerValve and AProjectilePopperMine call it.
class TUnk80195DB8 {
public:
    void Unk7F1FF90C(const TVector4 &a_rUnk1, const TPString8 &a_rUnk2,
                     const TPString8 &a_rUnk3, const TString8 &a_rUnk4,
                     const TString8 &a_rUnk5, TINT a_iUnk6,
                     const TVector4 &a_rUnk7, TINT a_iUnk8,
                     TFLOAT a_fUnk9) __asm__("fn_7F1FF90C");

    static TUnk80195DB8 *ms_pSingleton __asm__("lbl_80195DB8");
};

#endif
