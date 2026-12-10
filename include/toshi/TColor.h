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

// A colour from red, green, blue and alpha (0 to 1). Inlined, a constant
// argument still gets its constant-pool entry before the multiplication is
// folded: opaque white with a computed alpha (`(1.0f, 1.0f, 1.0f, a)`, the
// 0xFFFFFF00 mask) puts a 1.0f early in the function's pool.
inline TUINT32 Unk7F211480Colour(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB, TFLOAT a_fA)
{
    return (TINT)(a_fR * 255.0f) << 24 | (TINT)(a_fG * 255.0f) << 16 | (TINT)(a_fB * 255.0f) << 8 | (TINT)(a_fA * 255.0f);
}

#endif
