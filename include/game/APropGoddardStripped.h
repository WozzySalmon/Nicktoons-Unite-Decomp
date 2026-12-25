#ifndef GAME_APROPGODDARDSTRIPPED_H
#define GAME_APROPGODDARDSTRIPPED_H

#include "toshi/Defines.h"

// Stand-in for a removed inline member of this unit's class: its empty
// string is the four zero bytes after "bad_alloc" in the original .rodata.
class APropGoddardStripped {
public:
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *APropGoddardStripped::UnkStripped() { return ""; }

#endif
