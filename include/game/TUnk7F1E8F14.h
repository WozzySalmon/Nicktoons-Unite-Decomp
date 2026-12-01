#ifndef GAME_TUNK7F1E8F14_H
#define GAME_TUNK7F1E8F14_H

#include "toshi/Defines.h"

class TVector4;
class AParticle;

// The 0x70-byte object the question-mark prop holds at +0x180. Its unit,
// game/Unk7F1E8A5C.cpp, is still the original's code; the functions keep
// their addresses' names. Its first word is a pointer released by
// Unk7F1E8FDC; Unk7F1E8F20 and Unk7F1E9388 write its colour and size.
class TUnk7F1E8F14 {
public:
    TUnk7F1E8F14() __asm__("fn_7F1E8F14");
    // Zeroes the first word, then Unk7F1E8F20 with the same arguments.
    TUnk7F1E8F14(const TVector4 &a_rcVec, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F1E8EDC");
    void Unk7F1E8EDC(const TVector4 &a_rcVec, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F1E8EDC");
    void Unk7F1E8F20(const TVector4 &a_rcVector, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F1E8F20");
    void Unk7F1E8F50(AParticle *a_pParticle) __asm__("fn_7F1E8F50");
    void Unk7F1E8FDC() __asm__("fn_7F1E8FDC");
    void Unk7F1E9014(TFLOAT a_fUnk) __asm__("fn_7F1E9014");
    void Unk7F1E907C(const TVector4 &a_rcPosition, TFLOAT a_fUnk) __asm__("fn_7F1E907C");
    void Unk7F1E90B8(const TVector4 &a_rVec) __asm__("fn_7F1E90B8");
    void Unk7F1E9388(TFLOAT a_fUnk) __asm__("fn_7F1E9388");
    // Returns the vector at this+0x10, whose first word is at this+0.
    TVector4 *Unk7F1E9390() __asm__("fn_7F1E9390");

    TINT m_iUnk00;         // 0x0: a registered effect or particle
    TUINT8 m_aUnk04[0x50]; // 0x4..0x53
    TFLOAT m_fUnk54;       // 0x54: the colour's first component
    TUINT8 m_aUnk58[0x14]; // 0x58..0x6B
    TFLOAT m_fUnk6C;       // 0x6C: rat's timer (TUnk7F1FE5D0)
};

#endif
