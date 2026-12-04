#ifndef GAME_TUNK80195DB8_H
#define GAME_TUNK80195DB8_H

#include "game/TUnk7F1FE5D0.h"
#include "game/TUnk80195958.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class TPString8;

// The object whose pointer is at lbl_80195DB8. Its unit is still the
// original's code, so its effect-creating function keeps its address's name.
// Both APropCrockerValve and AProjectilePopperMine call it.
class TUnk80195DB8 {
public:
    TUnk80195DB8();
    virtual ~TUnk80195DB8();
    // Starts an effect and returns it (APlayerEntity uses the result).
    TUnk7F1FE5D0 *Unk7F1FF90C(const TVector4 &a_rUnk1, const TPString8 &a_rUnk2,
                     const TPString8 &a_rUnk3, const TString8 &a_rUnk4,
                     const TString8 &a_rUnk5, TINT a_iUnk6,
                     const TVector4 &a_rUnk7, TINT a_iUnk8,
                     TFLOAT a_fUnk9);
    static TUnk80195DB8 *ms_pSingleton __asm__("lbl_80195DB8");
    // A call: AMiniFleabot's slot 46 loads the pointer before evaluating the
    // other arguments.
    static TUnk80195DB8 *GetSingleton() { return ms_pSingleton; }
    void Unk7F1FFA1C(TFLOAT a_fDeltaTime);
    void Unk7F1FFA7C();
    void Unk7F1FFACC();

    TUINT8 m_aUnk00[0x10]; // 0x0
    TUnk7F1FE5D0 m_aRat[8]; // 0x10..0x60F: the eight rats in this unit

};

#endif
