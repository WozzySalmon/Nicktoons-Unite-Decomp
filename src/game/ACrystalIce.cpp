// Unit 0x7F1FB584-0x7F1FBA84 (was game/Unk7F1FB584.cpp):
// ACrystalIce (include/game/ACrystalIce.h).
// An ice crystal whose keyframed values drive its growth and whose slot 73
// orients its mesh with a random tilt.

#include <new>
#include "game/ACrystalIce.h"
#include "game/ARandom.h"
#include "game/AGameplayData.h"
#include "toshi/TMatrix44.h"

extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

TDEFINE_CLASS(ACrystalIce, ACrystal, 0x10000, 16);

ACrystalIce::ACrystalIce()
    : ACrystal()
{
    const AEffectTuning *pInner = AGameplayData::ms_pSingleton->m_pEffects;
    TFLOAT fUnk18 = pInner->m_fCrystalIceTime;
    TFLOAT fUnk1C = pInner->m_fCrystalIceFadeTime;

    m_oGrowScale.AddKey(1.8f / (fUnk18 * 0.4f), 1.8f);
    m_oGrowScale.AddKey(-1.8f / (fUnk18 * 0.6f), 0.0f);
    // 0.9f - 1.0f is 0xBDCCCCD0, the original's constant (not -0.1f).
    m_oOpacity.AddKey((0.9f - 1.0f) / (fUnk18 - fUnk1C), 0.9f);
    m_oOpacity.AddKey(-0.9f / fUnk1C, 0.0f);
}

void ACrystalIce::LoadModel(const TString8 &a_rModelName)
{
    ACrystal::LoadModel(a_rModelName);
    SetHalfSize(TVector4(0.2f, 0.4f, 0.2f, 1.0f));
}

void ACrystalIce::Spawn(const TVector4 &a_rcVec, const TVector4 &a_rcDirection)
{
    TMatrix44 oTransform;

    oTransform.GetTranslation() = a_rcVec;
    oTransform.LookAtDirection(a_rcDirection, TVector4::VEC_POSX);
    oTransform.RotateX2(-g_fHalfPi);

    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    TFLOAT fTwoPi = g_fTwoPi;
    oTransform.RotateY2(fTwoPi * pRandom->GetFloat());

    AEffectTuning *pInner = AGameplayData::ms_pSingleton->m_pEffects;
    TFLOAT fMin = pInner->m_fCrystalIceTilt;
    TFLOAT fNeg = -fMin;
    oTransform.RotateX2(fNeg + (fMin - fNeg) * pRandom->GetFloat());

    SetMatrix(oTransform);
    StartGrowing();
}
