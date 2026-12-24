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

// The parts of Unk7F211480Colour. Their names are made up, but not that there
// are this many: CSE starts again after 1,000 instructions, and where it does
// in six functions (AGUISaveSlot's two setups, AGoddardSlotSelect's
// OnInsertion, AInGamePlayerScreen's Unk01, AAbilityPod's and AWalkerChains's
// updates) gives the weight of one colour.
inline TFLOAT Unk7F211480Scale(TFLOAT a_fValue) { return a_fValue * 255.0f; }

inline TINT Unk7F211480ToInt(TFLOAT a_fValue)
{
    TINT iValue = (TINT)a_fValue;
    return iValue;
}

inline TINT Unk7F211480Channel(TFLOAT a_fValue) { return Unk7F211480ToInt(Unk7F211480Scale(a_fValue)); }

inline TUINT32 Unk7F211480Pack(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return a_iR << 24 | a_iG << 16 | a_iB << 8 | a_iA;
}

// A colour from red, green, blue and alpha (0 to 1). Inlined, a constant
// argument still gets its constant-pool entry before the multiplication is
// folded: opaque white with a computed alpha (`(1.0f, 1.0f, 1.0f, a)`, the
// 0xFFFFFF00 mask) puts a 1.0f early in the function's pool. Constant colours
// are written with it too: the 0.0f of a black one stays in a register.
inline TUINT32 Unk7F211480Colour(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB, TFLOAT a_fA)
{
    return Unk7F211480Pack(Unk7F211480Channel(a_fR), Unk7F211480Channel(a_fG), Unk7F211480Channel(a_fB), Unk7F211480Channel(a_fA));
}

#endif
