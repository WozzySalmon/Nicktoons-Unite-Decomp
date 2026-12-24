// Unit 0x7F1FB584-0x7F1FBA84 (was game/Unk7F1FB584.cpp):
// ACrystalIce (include/game/ACrystalIce.h).
// An ice crystal whose keyframed values drive its growth and whose slot 73
// orients its mesh with a random tilt.

#include <new>
#include "game/ACrystalIce.h"
#include "game/ARandom.h"
#include "game/TUnk8019599C.h"
#include "toshi/TMatrix44.h"

extern const TFLOAT g_fHalfPi __asm__("lbl_801984CC");
extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");

TDEFINE_CLASS(ACrystalIce, ACrystal, 0x10000, 16);

ACrystalIce::ACrystalIce()
    : ACrystal()
{
    const TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk34;
    TFLOAT fUnk18 = pInner->m_fUnk18;
    TFLOAT fUnk1C = pInner->m_fUnk1C;

    m_oUnk100.Unk7F1E4F90(1.8f / (fUnk18 * 0.4f), 1.8f);
    m_oUnk100.Unk7F1E4F90(-1.8f / (fUnk18 * 0.6f), 0.0f);
    // 0.9f - 1.0f is 0xBDCCCCD0, the original's constant (not -0.1f).
    m_oUnk144.Unk7F1E4F90((0.9f - 1.0f) / (fUnk18 - fUnk1C), 0.9f);
    m_oUnk144.Unk7F1E4F90(-0.9f / fUnk1C, 0.0f);
}

void ACrystalIce::Unk7F1FA050(const TString8 &a_rModelName)
{
    ACrystal::Unk7F1FA050(a_rModelName);
    SetHalfSize(TVector4(0.2f, 0.4f, 0.2f, 1.0f));
}

void ACrystalIce::Unk7F1FB784(const TVector4 &a_rcVec, const TVector4 &a_rcDirection)
{
    TMatrix44 oTransform;

    oTransform.GetTranslation() = a_rcVec;
    oTransform.LookAtDirection(a_rcDirection, TVector4::VEC_POSX);
    oTransform.Unk7F293218(-g_fHalfPi);

    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    TFLOAT fTwoPi = g_fTwoPi;
    oTransform.Unk7F2932B8(fTwoPi * pRandom->GetFloat());

    TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk34;
    TFLOAT fMin = pInner->m_fUnk20;
    TFLOAT fNeg = -fMin;
    oTransform.Unk7F293218(fNeg + (fMin - fNeg) * pRandom->GetFloat());

    SetMatrix(oTransform);
    Unk7F1FA0E4();
}
