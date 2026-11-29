#ifndef GAME_TUNK80195D40_H
#define GAME_TUNK80195D40_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_80195D40. Only the
// function APickupSolid's constructor calls on it is known; its own unit is
// still the original's code. The name is the singleton's address.
class TUnk80195D40 {
public:
    // The caller passes the pickup and 2.0f; fn_7F1D947C uses only its this
    // (checked in its own code), but the original's caller has both.
    void Unk7F1D947C(void *a_pPickup, TFLOAT a_fUnk) __asm__("fn_7F1D947C");

    static TUnk80195D40 *ms_pSingleton __asm__("lbl_80195D40");
};

#endif
