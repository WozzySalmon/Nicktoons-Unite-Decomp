#ifndef GAME_ARCCOSINE_H
#define GAME_ARCCOSINE_H

#include "toshi/Defines.h"

// The C library's arc cosine (de Blob's TMath::ACos); TVector4.cpp
// declares it too.
TFLOAT acosf(TFLOAT a_fValue) __asm__("__ieee754_acosf");

#endif
