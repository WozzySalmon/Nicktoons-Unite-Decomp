// Unit 0x7F1AA84C-0x7F1AAE5C: the three random helpers
// (include/game/Unk7F1AA84C.h). ATeleportBlocker, after them, is its own
// file (game/ATeleportBlocker.cpp).

#include <new>
#include "game/Unk7F1AA84C.h"
#include "game/ARandom.h"

TVector4 &Unk7F1AA84C(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TVector4 oVec;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    oVec = TVector4::VEC_ZERO;

    TFLOAT fMin = a_fUnk1 / a_iUnk2;
    TFLOAT fMax = a_fUnk1 / a_iUnk1;
    oVec.x = ((fMax - fMin) * pRandom->GetFloat() + fMin) * a_pcBox->x;

    fMin = -a_fUnk2;
    fMax = -a_fUnk2 / a_iUnk1;
    oVec.y = (fMax - fMin) * pRandom->GetFloat() + fMin;

    pRandom->GetFloat();
    oVec.z = a_pcBox->z;

    a_rOut = oVec;
    return a_rOut;
}

TVector4 &Unk7F1AAA8C(TVector4 &a_rOut, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TVector4 oVec = TVector4::VEC_ZERO;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    TFLOAT fMin, fMax;

    if (pRandom->GetInt(2) == 0) {
        fMin = -a_fUnk1 / a_iUnk1;
        fMax = -a_fUnk1 / a_iUnk2;
    } else {
        fMin = a_fUnk1 / a_iUnk2;
        fMax = a_fUnk1 / a_iUnk1;
    }
    oVec.x = (fMax - fMin) * pRandom->GetFloat() + fMin;

    fMin = -a_fUnk2;
    fMax = -a_fUnk2 / a_iUnk1;
    oVec.y = (fMax - fMin) * pRandom->GetFloat() + fMin;

    if (pRandom->GetInt(2) == 0) {
        fMin = -a_fUnk1 / a_iUnk1;
        fMax = -a_fUnk1 / a_iUnk2;
    } else {
        fMin = a_fUnk1 / a_iUnk2;
        fMax = a_fUnk1 / a_iUnk1;
    }
    oVec.z = (fMax - fMin) * pRandom->GetFloat() + fMin;

    a_rOut = oVec;
    return a_rOut;
}

// Stand-in, not code: the 0.0f follows the two helpers' int-to-float
// constants in the original's .rodata.
TFLOAT TUnk7F1AA84C::UnkStrippedZero()
{
    return 0.0f;
}

TINT Unk7F1AAE10(TINT a_iMin, TINT a_iMax)
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;

    if (a_iMin == a_iMax)
        return a_iMin;
    return pRandom->GetInt(a_iMax - a_iMin) + a_iMin;
}
