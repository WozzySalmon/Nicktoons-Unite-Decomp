#ifndef GAME_AMENUFONT_H
#define GAME_AMENUFONT_H

#include "toshi/Defines.h"

// The font whose pointer is AMenuFont::ms_pSingleton (game/AFrontEndSplashState.cpp and
// game/AWeaponUpgradeInfoState.cpp measure text with it).
// include/game/ALoadingScreenState.h's ALargeFont, the font in
// g_pLargeFont, calls the same width function.
class AMenuFont {
public:
    // The width of a_wszText at a_fScale?
    TFLOAT GetWidth(const TWCHAR *a_wszText, TFLOAT a_fScale) __asm__("GetTextWidth__9T2GUIFontPCUsf");
    TFLOAT GetLineHeight() __asm__("GetLineHeight__9T2GUIFont");
    TFLOAT GetLinesMargin() __asm__("GetLinesMargin__9T2GUIFont");

    static AMenuFont *ms_pSingleton __asm__("_9AMenuFont.ms_pSingleton");
    // The game's two other fonts (the credits use all three).
    static AMenuFont *ms_pMediumFont __asm__("g_pMediumFont");
    static AMenuFont *ms_pElektronFont __asm__("g_pElektronFont");
    static AMenuFont *ms_pLargeFont __asm__("g_pLargeFont");
};

#endif
