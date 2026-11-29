#ifndef GAME_TUNK7F2015DC_H
#define GAME_TUNK7F2015DC_H

#include "toshi/Unk7F28ED54.h"

// A 0x50-byte vector element: the curve plus four bytes of padding. The
// elements are constructed by fn_7F2015DC.
class TUnk7F2015DC {
public:
    TUnk7F28ED54 m_oCurve; // 0x0
    TUINT8 m_aUnk4C[4];    // 0x4C

    void Set(const TVector4 &a_rP0, const TVector4 &a_rP1, const TVector4 &a_rP2, const TVector4 &a_rP3)
    {
        m_oCurve.Set(a_rP0, a_rP1, a_rP2, a_rP3);
    }
};

#endif
