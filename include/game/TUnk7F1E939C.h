#ifndef GAME_TUNK7F1E939C_H
#define GAME_TUNK7F1E939C_H

#include "toshi/Defines.h"

class ANTCharEntity;

// The 0x60-byte helper Vlad builds at +0x4B0. Its unit (part of
// game/Unk7F1E8A5C.cpp) is still the original's code, so the names are the
// addresses of its functions.
class TUnk7F1E939C {
public:
    TUnk7F1E939C(ANTCharEntity *a_pOwner) __asm__("fn_7F1E939C");
    ~TUnk7F1E939C(); // fn_7F1E98E8

    void Unk7F1E9F34(TFLOAT a_fDeltaTime) __asm__("fn_7F1E9F34");
    void Unk7F1E9C44() __asm__("fn_7F1E9C44");
    void Unk7F1E9EE8() __asm__("fn_7F1E9EE8");
    void Unk7F1E9EB0() __asm__("fn_7F1E9EB0");
    void Unk7F1EA844() __asm__("fn_7F1EA844");

    TUINT8 m_aUnk00[0x3C]; // 0x00..0x3B
    TINT m_iUnk3C;         // 0x3C
    TUINT8 m_aUnk40[0x20]; // 0x40..0x5F
};

#endif
