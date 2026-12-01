#ifndef GAME_TUNK7F1E5474_H
#define GAME_TUNK7F1E5474_H

#include "toshi/Defines.h"

class TVector4;

// The 0xA0-byte object at AActorHarvesterSuck+0x170. Its unit
// (game/Unk7F1E4F50.cpp) is still the original's code, so its functions
// keep their addresses' names. fn_7F1E5474 constructs it (it returns
// `this`) and its destructor frees the two counted objects at 0x98/0x9C
// when the in-charge flag's bit 0 is set.
class TUnk7F1E5474 {
public:
    TUnk7F1E5474() __asm__("fn_7F1E5474");
    ~TUnk7F1E5474();

    void Unk7F1E59D8(TVector4 *a_pVec1, TVector4 *a_pVec2, const TVector4 &a_rVec) __asm__("fn_7F1E59D8");
    void Unk7F1E5AB0() __asm__("fn_7F1E5AB0");
    void Unk7F1E5AF8() __asm__("fn_7F1E5AF8");
    void Unk7F1E5BF8(TVector4 *a_pVec1, TVector4 *a_pVec2, const TVector4 &a_rVec, TFLOAT a_fUnk) __asm__("fn_7F1E5BF8");
    void Unk7F1E5CEC() __asm__("fn_7F1E5CEC");
    void Unk7F1E5B74() __asm__("fn_7F1E5B74");

    TINT m_iUnk00; // 0x0
    TUINT8 m_aUnk04[0x9C];
};

#endif
