#ifndef TOSHI_UNK7F28ED54_H
#define TOSHI_UNK7F28ED54_H

#include "toshi/TVector4.h"

// A curve through four control points (0x4C bytes) that keeps its length and
// 1 / length; game/Unk7F200B7C.cpp uses it. The evaluation and the length
// (fn_7F28FEE8, fn_7F29015C, with a basis matrix) are in
// game/Unk7F28F5D8.cpp. Not in the other Toshi games: the names are made up.
// The code is in src/toshi/Unk7F28ED54.cpp.
class TUnk7F28ED54 {
public:
    TUnk7F28ED54();
    virtual ~TUnk7F28ED54();

    // Sets the four points and works out the length again.
    void Set(const TVector4 &a_rP0, const TVector4 &a_rP1, const TVector4 &a_rP2, const TVector4 &a_rP3) __asm__("fn_7F28EE50");
    // The point at a_fT.
    TVector4 GetPoint(TFLOAT a_fT) const __asm__("fn_7F28EF08");
    void UpdateLength() __asm__("fn_7F28EF6C");

    TVector4 m_oP0;       // 0x0
    TVector4 m_oP1;       // 0x10
    TVector4 m_oP2;       // 0x20
    TVector4 m_oP3;       // 0x30
    TFLOAT m_fLength;     // 0x40: -1 until Set
    TFLOAT m_fInvLength;  // 0x44
};

#endif
