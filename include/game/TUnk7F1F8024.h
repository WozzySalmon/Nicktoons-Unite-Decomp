#ifndef GAME_TUNK7F1F8024_H
#define GAME_TUNK7F1F8024_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"

class AModelInstance;

// A 0xC-byte holder of a model (0), a float (4) and a bone index (8).
// Its functions are compiled in game/Unk7F1F8024.cpp, so they keep their
// addresses' names here.
class TUnk7F1F8024 {
public:
    TUnk7F1F8024 *Initialise() __asm__("fn_7F1F8024");
    void Unk7F1F8128(TINT a_iUnk) __asm__("fn_7F1F8128");
    void Set(TINT a_iIndex, TFLOAT a_fValue) __asm__("fn_7F1F8238");
    void Unk7F1F8244(TINT a_iUnk) __asm__("fn_7F1F8244");
    void Unk7F1F8268(const TMatrix44 &a_rMatrix) __asm__("fn_7F1F8268");
    void Unk7F1F82B0(TFLOAT a_fFirst, TFLOAT a_fSecond) __asm__("fn_7F1F82B0");
    void Unk7F1F828C(const TVector4 &a_rPosition) __asm__("fn_7F1F828C");

    AModelInstance *m_pModel; // 0x0
    TFLOAT m_fValue;          // 0x4
    TINT m_iIndex;            // 0x8
};

#endif
