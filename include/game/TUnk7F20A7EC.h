#ifndef GAME_TUNK7F20A7EC_H
#define GAME_TUNK7F20A7EC_H

#include "toshi/Defines.h"

// Free functions in game/Unk7F202744.cpp that take the object in r3.
TINT Unk7F20A7EC(void *a_pObj) __asm__("fn_7F20A7EC");
TFLOAT Unk7F209F18(void *a_pObj) __asm__("GetAlpha__14TUnkGUIElement");
void Unk7F209E5C(void *a_pObj, TFLOAT a_fValue) __asm__("SetAlpha__14TUnkGUIElementf");

#endif
