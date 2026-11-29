#ifndef GAME_TUNK80195F28_H
#define GAME_TUNK80195F28_H

#include "toshi/Defines.h"

// The object in lbl_80195F28. Its list of names at 0x1C4 is searched by
// Unk7F245634, which returns the index of a matching name (-1 otherwise).
class TUnk80195F28 {
public:
    TINT Unk7F245634(const char *a_pName) __asm__("fn_7F245634");

    static TUnk80195F28 *ms_pSingleton __asm__("lbl_80195F28");
};

#endif
