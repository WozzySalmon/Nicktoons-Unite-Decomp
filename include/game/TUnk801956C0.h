#ifndef GAME_TUNK801956C0_H
#define GAME_TUNK801956C0_H

#include "toshi/Defines.h"

// The font whose pointer is lbl_801956C0 (game/AFrontEndSplashState.cpp and
// game/AWeaponUpgradeInfoState.cpp measure text with it).
// include/game/ALoadingScreenState.h's TUnk801956CC, the font in
// lbl_801956CC, calls the same width function.
class TUnk801956C0 {
public:
    // The width of a_wszText at a_fScale?
    TFLOAT GetWidth(const TWCHAR *a_wszText, TFLOAT a_fScale) __asm__("fn_7F2AD250");

    static TUnk801956C0 *ms_pSingleton __asm__("lbl_801956C0");
};

#endif
