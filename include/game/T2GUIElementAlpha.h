#ifndef GAME_T2GUIELEMENTALPHA_H
#define GAME_T2GUIELEMENTALPHA_H

#include "toshi/Defines.h"

// Free functions in game/AInGameHud.cpp that take the object in r3.
TFLOAT T2GUIElement_GetAlpha(void *a_pObj) __asm__("GetAlpha__12T2GUIElement");
void T2GUIElement_SetAlpha(void *a_pObj, TFLOAT a_fValue) __asm__("SetAlpha__12T2GUIElementf");

#endif
