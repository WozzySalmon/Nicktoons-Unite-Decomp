#ifndef TOSHI_TMATHFUNCTIONS_H
#define TOSHI_TMATHFUNCTIONS_H

#include "toshi/Defines.h"

// The C library's float maths functions (newlib's math.h). Where newlib
// has a wrapper that checks for errors, the game calls the unchecked version
// (__ieee754_...) directly.
TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf");
TFLOAT cosf(TFLOAT a_fValue) __asm__("cosf");
TFLOAT tanf(TFLOAT a_fValue) __asm__("tanf");
TFLOAT asinf(TFLOAT a_fValue) __asm__("__ieee754_asinf");
TFLOAT acosf(TFLOAT a_fValue) __asm__("__ieee754_acosf");
TFLOAT atan2f(TFLOAT a_fY, TFLOAT a_fX) __asm__("__ieee754_atan2f");
TFLOAT sqrtf(TFLOAT a_fValue) __asm__("__ieee754_sqrtf");
TFLOAT fmodf(TFLOAT a_fA, TFLOAT a_fB) __asm__("__ieee754_fmodf");

#endif
