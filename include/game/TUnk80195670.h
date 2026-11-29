#ifndef GAME_TUNK80195670_H
#define GAME_TUNK80195670_H

#include "toshi/TVector4.h"

// The object fn_7F01FEE4 returns (the pointer at 0x4 of the object at
// lbl_80195670); it has a position at 0x30.
class TUnk7F01FEE4 {
public:
    TUINT8 m_aUnk0[0x30];
    TVector4 m_vPosition; // 0x30 (ACameraHelper)
    TVector4 m_vUnk40;    // 0x40 (AFxTorch and APropPrismMain measure distances to it)
};

// Placeholder for the object whose pointer is at lbl_80195670 (unknown; its
// unit is still the original's code).
class TUnk80195670 {
public:
    TUnk7F01FEE4 *GetUnk4() __asm__("fn_7F01FEE4");

    static TUnk80195670 *ms_pSingleton __asm__("lbl_80195670");
};

#endif
