// Unit 0x7F1AA84C-0x7F1AB218 (was game/Unk7F1AA84C.cpp): ATeleportBlocker
// (include/game/ATeleportBlocker.h) and the three random helpers before it
// (include/game/Unk7F1AA84C.h).

#include <new>
#include "game/Unk7F1AA84C.h"
#include "game/ATeleportBlocker.h"
#include "game/ARandom.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F069E78.h"

TVector4 &Unk7F1AA84C(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TVector4 oVec;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    oVec = TVector4::VEC_ZERO;

    TFLOAT fMin = a_fUnk1 / a_iUnk2;
    TFLOAT fMax = a_fUnk1 / a_iUnk1;
    oVec.x = ((fMin - fMax) * pRandom->GetFloat() + fMax) * a_pcBox->x;

    fMin = -a_fUnk2 / a_iUnk1;
    oVec.y = (fMin - -a_fUnk2) * pRandom->GetFloat() + fMin;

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

    fMin = -a_fUnk2 / a_iUnk1;
    fMax = -a_fUnk2;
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

TDEFINE_CLASS(ATeleportBlocker, ANTWorldEntity, 0, 16);

ATeleportBlocker::ATeleportBlocker()
    : m_iUnkD0(1)
    , m_iUnkD4(0)
{
}

ATeleportBlocker::~ATeleportBlocker()
{
    delete m_pUnk20;
}

// Stand-in, not code: the 0.0f follows this file's "bad_alloc" in the
// original's .rodata, before slot 34's strings.
TFLOAT ATeleportBlocker::UnkStrippedZero()
{
    return 0.0f;
}

void ATeleportBlocker::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);

    TVector4 oVec;
    a_pProperties->Unk7F069D88(oVec, "AABBDimensions");
    Unk7F082B04(oVec);
    Unk7F0827A0();

    m_pUnk20 = new TUnk7F068444(this, 0);
    a_pProperties->Unk7F069E98(m_iUnkD0, "PreventTeleportIntoArea");
    a_pProperties->Unk7F069E98(m_iUnkD4, "PreventTeleportOutOfArea");
}

// Stand-in, not code: the -1.0f follows this function's strings in the
// original's .rodata, before the class's vtables.
TFLOAT ATeleportBlocker::UnkStrippedNegOne()
{
    return -1.0f;
}

void ATeleportBlocker::Unk7F084654()
{
    TVector4 oVec = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = oVec;
    m_pUnk20->m_vUnk20 = *Unk7F084640();
}
