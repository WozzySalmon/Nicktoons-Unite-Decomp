#ifndef GAME_ACURVEELEMENT_H
#define GAME_ACURVEELEMENT_H

#include "toshi/ACurve.h"

// A 0x50-byte vector element: the curve plus four bytes of padding. The
// elements are constructed by T2DynamicVector<ACurveElement>::PushBack.
class ACurveElement {
public:
    ACurve m_oCurve; // 0x0
    TUINT8 m_aUnk4C[4];    // 0x4C

    void Set(const TVector4 &a_rP0, const TVector4 &a_rP1, const TVector4 &a_rP2, const TVector4 &a_rP3)
    {
        m_oCurve.Set(a_rP0, a_rP1, a_rP2, a_rP3);
    }
};

#endif
