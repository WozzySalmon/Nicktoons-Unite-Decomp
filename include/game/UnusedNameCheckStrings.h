#ifndef GAME_UNUSEDNAMECHECKSTRINGS_H
#define GAME_UNUSEDNAMECHECKSTRINGS_H

#include "toshi/Defines.h"

// Several units' .rodata start with this message and an empty string, right
// after "bad_alloc", and no code uses them (AAnimationBreakpointAnimation's
// and AAnimationBreakpointFrame's). GCC writes the strings of every inline
// function it parses, even one it never emits, so they likely come from an
// inline function in a header those files include, perhaps one that checks
// a name's length. That header is unknown: this stand-in, never emitted,
// gives the same bytes. Include it right after <new>.
inline void UnusedNameCheckStrings(const TCHAR **a_ppOut)
{
    a_ppOut[0] = "[ERROR] %s is to long, needs to be less then %d characters\n";
    a_ppOut[1] = "";
}

#endif
