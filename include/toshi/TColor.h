#ifndef TOSHI_TCOLOR_H
#define TOSHI_TCOLOR_H

#include "toshi/Defines.h"

// A colour packed into one word (Toshi's TColor, as in OpenBarnyard, which
// also names the bytes). GCC 2.95 has no constant-expression constructors,
// so a global set from a TColor is set by its unit's static initialiser
// (game/AParticle.cpp's start colour).
struct TColor {
    TColor(TUINT32 a_uiColor) : m_uiValue(a_uiColor) {}

    TUINT32 m_uiValue;
};

#endif
