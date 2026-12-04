// Unit with no code (between game/Unk7F18ADD0.cpp and
// game/ATimmyWeapon.cpp): its .rodata (0x8008C860) is only the "bad_alloc"
// every unit including <new> has, and its .sdata (0x80195C38) eight zero
// bytes nothing reads. The original linker left out its functions.

#include <new>
#include "toshi/Defines.h"

TINT lbl_80195C38[2] = { 0, 0 };
