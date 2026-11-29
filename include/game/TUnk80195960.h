#ifndef GAME_TUNK80195960_H
#define GAME_TUNK80195960_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_80195960 (its own unit
// is still the original's code): ASBL1SandyEscortState calls it the state
// controller. Only the members other units use so far; its functions keep
// their addresses' names.
class TUnk80195960 {
public:
    void Unk7F070FF4(TINT a_iUnk) __asm__("fn_7F070FF4");
    void Unk7F071F60(TINT a_iValue, TFLOAT a_f1, TFLOAT a_f2) __asm__("fn_7F071F60");

    TUINT8 m_aUnk00[0x164];
    void *m_pUnk164; // 0x164

    static TUnk80195960 *ms_pSingleton __asm__("lbl_80195960");
};

#endif
