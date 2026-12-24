#ifndef GAME_TUNK7F1E147C_H
#define GAME_TUNK7F1E147C_H

#include "toshi/Defines.h"

// Looks up a pooled name in the string manager's two-name table (0x7F1E147C
// compares against two pointers at lbl_80195D58 and returns 0 or 1).
TINT GetDripKind(const char *a_szName) __asm__("fn_7F1E147C");

#endif
