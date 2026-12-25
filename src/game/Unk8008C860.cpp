// Unit with no code (between game/APowerupDataFile.cpp and
// game/ATimmyWeapon.cpp): its .rodata (0x8008C860) is only the "bad_alloc"
// every unit including <new> has, and its .sdata (0x80195C38) eight zero
// bytes nothing reads. The original linker left out its functions.

#include <new>
#include "toshi/Defines.h"

TINT g_aiUnusedPair[2] = { 0, 0 };
