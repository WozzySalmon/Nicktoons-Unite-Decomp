#ifndef GAME_TUNK801956B8_H
#define GAME_TUNK801956B8_H

#include "toshi/Defines.h"

// The object whose pointer is at lbl_801956B8. Its unit is still the
// original's code, so the function keeps its address's name.
class TUnk801956B8 {
public:
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }

    void Unk7F02F6F4(TINT a_iUnk, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3,
                     TINT a_iUnk4) __asm__("fn_7F02F6F4");

    TUINT8 m_aUnk00[0x408];
    TINT m_iUnk408; // 0x408: toggled by AFlyThroughState's state changes

    static TUnk801956B8 *ms_pSingleton __asm__("lbl_801956B8");
};

#endif
