#ifndef GAME_ARANDOMHELPERS_H
#define GAME_ARANDOMHELPERS_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The three free functions before ATeleportBlocker's class in the original
// unit, named after their addresses. The first two draw a random position
// from a box; the third draws a random integer in [a_iMin, a_iMax). They are
// defined in game/ARandomHelpers.cpp, so symbols.txt holds their mangled names.
TVector4 &GetRandomInBox(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2);
TVector4 GetRandomThrowVelocity(TINT a_iUnk1, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2);
TINT GetRandomInt(TINT a_iMin, TINT a_iMax);

// Stand-in for a member of a class in this source file that the original
// linker removed: its 0.0f is the four bytes before the next file's
// "bad_alloc". Declared as an ordinary member as in AShieldCrockerValve.
class ARandomHelpersStripped {
public:
    TSTRIPPED TFLOAT UnkStrippedZero();
};

#endif
