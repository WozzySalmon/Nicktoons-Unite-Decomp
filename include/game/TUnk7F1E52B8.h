#ifndef GAME_TUNK7F1E52B8_H
#define GAME_TUNK7F1E52B8_H

#include "toshi/Defines.h"

class TVector4;

// The 0x10-byte object at AWeaponGhostFist+0x10 and +0x20. Its unit
// (game/Unk7F1E4F50.cpp) is still the original's code, so the other
// functions here keep their addresses' names. fn_7F1E52F8 is its destructor
// (bit 0 of its in-charge flag frees the object).
class TUnk7F1E52B8 {
public:
    TUnk7F1E52B8() __asm__("fn_7F1E52B8");
    ~TUnk7F1E52B8();
    void Unk7F1E5320(const TVector4 &a_rVec) __asm__("fn_7F1E5320");
    void Unk7F1E53A8() __asm__("fn_7F1E53A8");
    void Unk7F1E5410(const TVector4 &a_rVec) __asm__("fn_7F1E5410");

    TINT m_unk00[4];
};

#endif
