#ifndef GAME_TUNK80195D88_H
#define GAME_TUNK80195D88_H

// Placeholder for the object whose pointer is at lbl_80195D88 (its own unit,
// game/Unk7F1F8024.cpp, is still the original's code). ABoxGhost registers
// itself with it when bit 4 of its 0xB8 byte is set and takes it out again
// when that bit is cleared. Only the two functions it calls are declared,
// with their addresses' names.
#include "toshi/Defines.h"

class ANTWorldEntity;

class TUnk80195D88 {
public:
    void Unk7F1F85B4(ANTWorldEntity *a_pEntity, TFLOAT a_fValue) __asm__("fn_7F1F85B4");
    void Unk7F1F8718(ANTWorldEntity *a_pEntity) __asm__("fn_7F1F8718");

    static TUnk80195D88 *ms_pSingleton __asm__("lbl_80195D88");
};

#endif
