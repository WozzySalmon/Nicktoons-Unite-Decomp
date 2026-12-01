#ifndef GAME_TUNK7F1DC898_H
#define GAME_TUNK7F1DC898_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class TVector4;

// The 0xC0-byte helper APlankton constructs twice. Its own unit is still the
// original's code; the functions here are the ones APlankton calls.
class TUnk7F1DC898 {
public:
    TUnk7F1DC898() __asm__("fn_7F1DC898");
    void Unk7F1DC960(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("fn_7F1DC960");
    void Unk7F1DCBC0(TINT a_iUnk) __asm__("fn_7F1DCBC0");
    void Unk7F1DD090(const TVector4 &a_rVec, TFLOAT a_fDeltaTime) __asm__("fn_7F1DD090");
    void Unk7F1DCDE4(const TVector4 &a_rVec1, const TVector4 &a_rVec2) __asm__("fn_7F1DCDE4");

    TUINT8 m_aUnk00[0x68]; // 0x00..0x67
    TINT m_iUnk68;         // 0x68
    TINT m_iUnk6C;         // 0x6C
    TUINT8 m_aUnk70[0x30]; // 0x70..0x9F
    TVector4 m_vUnkA0;     // 0xA0
    TUINT8 m_aUnkA4[0x10]; // 0xB0..0xBF
};

#endif
