#ifndef GAME_TUNK7F1E37D8_H
#define GAME_TUNK7F1E37D8_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"

class TPString8;
class TVector4;

// The 0x40-byte block at +0xAD0 of the walker: it keeps a name and aims a
// camera/search effect in a direction. The constructor and the direction
// setter keep their addresses' names.
class TUnk7F1E37D8 {
public:
    TUnk7F1E37D8(const TPString8 &a_rName, TFLOAT a_fUnk) __asm__("fn_7F1E37D8");
    void Unk7F1E382C(const TVector4 &a_rVec) __asm__("fn_7F1E382C");
    void Unk7F1E3988() __asm__("fn_7F1E3988");
    void Unk7F1E39DC(const TVector4 &a_rVec, TFLOAT a_fUnk) __asm__("fn_7F1E39DC");

    TUINT8 m_aUnk00[0x4];  // 0x00..0x03
    TPString8 m_strName;   // 0x04
    TUINT8 m_aUnk08[0x38]; // 0x08..0x3F
};

#endif
