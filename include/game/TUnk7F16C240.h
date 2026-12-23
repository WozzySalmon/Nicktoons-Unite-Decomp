#ifndef GAME_TUNK7F16C240_H
#define GAME_TUNK7F16C240_H

#include "toshi/Defines.h"

// Two free functions in game/AProjectile.cpp's unit; their names are unknown.
// Unk7F16C368 maps a pooled string to one of ten numbers, and Unk7F16C240
// turns that number into a random pickup type.
TINT Unk7F16C240(TINT a_iType) __asm__("fn_7F16C240");
TINT Unk7F16C368(const TCHAR *a_szName) __asm__("fn_7F16C368");

#endif
