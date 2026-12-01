#ifndef GAME_TUNK7F07E9D4_H
#define GAME_TUNK7F07E9D4_H

#include "toshi/Defines.h"
class TVector4;

// Free functions in the player unit: the player index is passed in r3.
void Unk7F07E9D4(TVector4 *a_pOut, TINT a_iPlayer) __asm__("fn_7F07E9D4");
TFLOAT Unk7F07E8F8(TINT a_iPlayer) __asm__("fn_7F07E8F8");

#endif
