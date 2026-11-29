#ifndef GAME_TUNK80195D88_H
#define GAME_TUNK80195D88_H

// Placeholder for the object whose pointer is at lbl_80195D88 (its own unit,
// game/Unk7F1F8024.cpp, is still the original's code). ABoxGhost registers
// itself with it when bit 4 of its 0xB8 byte is set and takes it out again
// when that bit is cleared. Only the two functions it calls are declared,
// with their addresses' names.
#include "toshi/Defines.h"

class ANTWorldEntity;

// A registration created by Unk7F1F85B4: the entity at 0, its effect at 4,
// and eight flags at 8. APropTutorial keeps the pointer in its 0x228 slot
// and passes it to the two functions named after their addresses.
class TUnk7F1F8410 {
public:
    void Unk7F1F84D8(TFLOAT a_fValue) __asm__("fn_7F1F84D8");
    void Unk7F1F8520(TFLOAT a_fValue) __asm__("fn_7F1F8520");

    TUINT8 m_aUnk00[0x30];
};

class TUnk80195D88 {
public:
    TUnk7F1F8410 *Unk7F1F85B4(ANTWorldEntity *a_pEntity, TFLOAT a_fValue) __asm__("fn_7F1F85B4");
    void Unk7F1F8718(ANTWorldEntity *a_pEntity) __asm__("fn_7F1F8718");

    static TUnk80195D88 *ms_pSingleton __asm__("lbl_80195D88");
};

#endif
