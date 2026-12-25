#ifndef GAME_ASCREENCONVERSION_H
#define GAME_ASCREENCONVERSION_H

#include "toshi/Defines.h"
class TVector4;

// Collision test in game/Unk7F055EAC.cpp.
TBOOL ConvertWorldToScreenClipped(TINT a_i0, const TVector4 *a_p0, const TVector4 *a_p1,
                  TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("ConvertWorldToScreenClipped__9ARendererP8TVector4T1ffff");

#endif
