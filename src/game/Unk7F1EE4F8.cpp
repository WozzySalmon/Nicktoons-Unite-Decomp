// Unit 0x7F1EE4F8-0x7F1EE95C: the glow Jimmy's shield keeps three of
// (TUnk7F1EE708): a model that is turned to face one of six directions in
// turn. The original's source file ends here; the effect class that follows
// is in game/Unk7F1EE95C.cpp.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F1EE708.h"

const TCHAR *TUnk7F1EE708::UnkStripped()
{
    return "";
}

const TFLOAT TUnk7F1EE708::ms_aafDirections[3][2][4] = {
    { { 1.0f, 0.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 0.0f, 1.0f } },
    { { 0.0f, -1.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f, 1.0f } },
    { { 0.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, -1.0f, 1.0f } },
};

TUnk7F1EE708::TUnk7F1EE708() : m_iUnk8(0)
{
    TUnk7F05EF50 *pModels = TUnk7F05EF50::ms_pSingleton;
    m_refModel = TNULL;
    m_refModel = pModels->Unk7F05F25C(TString8("fx_jnshieldhexagon", TNULL));
    m_refModel->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_refModel->Unk7F05C010(0);
    m_refModel->Unk7F05C808();
}

TUnk7F1EE708::~TUnk7F1EE708()
{
    AModelInstance *pModel = m_refModel;
    if (pModel != TNULL) {
        m_refModel = TNULL;
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
    }
}

void TUnk7F1EE708::Unk7F1EE700(TINT a_iUnk)
{
    m_uiUnk4 = a_iUnk;
}

void TUnk7F1EE708::Unk7F1EE708(const TVector4 &a_rcVec)
{
    m_fUnkC = (TFLOAT)m_uiUnk4 * -0.53333336f;
    m_refModel->Unk7F05BEC0(a_rcVec);
    Unk7F1EE820();
    m_refModel->Unk7F05C5A0(Unk7F1EE8F8());
    m_refModel->Unk7F05C010(1);
}

void TUnk7F1EE708::Unk7F1EE794()
{
    m_refModel->Unk7F05C010(0);
}

void TUnk7F1EE708::Unk7F1EE7BC(TFLOAT a_fUnk)
{
    m_fUnkC += a_fUnk;
    if (!(m_fUnkC < 1.6f)) {
        m_fUnkC -= 1.6f;
        Unk7F1EE820();
    }
    m_refModel->Unk7F05C5A0(Unk7F1EE8F8());
}

void TUnk7F1EE708::Unk7F1EE820()
{
    TVector4 vDirection;
    TVector4 *pDirection = &vDirection;
    // The table's offset (two pairs of 16-byte vectors per axis) is added
    // to its address after the sum: the original's order of operations.
    pDirection->Unk7F298D20(*(const TVector4 *)((const TUINT8 *)ms_aafDirections + (m_uiUnk4 * 32 + m_iUnk8 * 16)));
    m_iUnk8 = (m_iUnk8 + 1) & 1;
    TMatrix44 oMatrix;
    m_refModel->Unk7F05BDBC(oMatrix);
    const TVector4 &rNegY = TVector4::VEC_NEGY;
    if (!(TMath::Abs(pDirection->Unk7F299154(rNegY)) <= 0.9f))
        oMatrix.Unk7F2933F8(*pDirection, TVector4::VEC_POSZ);
    else
        oMatrix.Unk7F2933F8(*pDirection, rNegY);
    m_refModel->Unk7F05BBDC(oMatrix);
}

TFLOAT TUnk7F1EE708::Unk7F1EE8F8()
{
    TFLOAT fAlpha = m_fUnkC;
    if (!(fAlpha > 0.0f))
        return 0.0f;
    if (!(fAlpha <= 0.8f))
        fAlpha = 1.6f - fAlpha;
    return fAlpha;
}

void TUnk7F1EE708::Unk7F1EE938(const TVector4 &a_rcVec)
{
    m_refModel->Unk7F05BEC0(a_rcVec);
}
