// Unit 0x7F1F0768-0x7F1F0CBC: TUnk7F1F0768, the "fx_dpshieldghost" model
// effect the Danny shield keeps three of (include/game/TUnk7F1F0768.h).
#include <new>
#include "game/AShieldDanny.h" // its stripped inline adds the "" after "bad_alloc"
#include "game/TUnk7F1F0768.h"
#include "game/TUnk7F05EF50.h"
#include "game/ACameraCollisionEdge.h"

TUnk7F1F0768::TUnk7F1F0768()
    : m_fUnk4(0.0f)
{
    TUnk7F05EF50 *pMgr = TUnk7F05EF50::ms_pSingleton;
    {
        TString8 sName("fx_dpshieldghost");
        m_pModel0 = pMgr->Unk7F05F25C(sName);
    }
    m_pModel0->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pModel0->Unk7F05C010(0);
    m_pModel0->Unk7F05C808();
}

TUnk7F1F0768::~TUnk7F1F0768()
{
    AModelInstance *pModel = m_pModel0;
    if (pModel != TNULL) {
        m_pModel0 = TNULL;
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
    }
}

void TUnk7F1F0768::Unk7F1F0978(const TString8 &a_rName)
{
    AModelInstance *pModel = m_pModel0;
    if (pModel != TNULL) {
        m_pModel0 = TNULL;
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
    }
    m_pModel0 = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(a_rName);
    m_pModel0->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pModel0->Unk7F05C010(0);
    m_pModel0->Unk7F05C808();
}

void TUnk7F1F0768::Unk7F1F0AB0(const TMatrix44 &a_rcMatrix, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_pModel0->Unk7F05BBDC(a_rcMatrix);
    m_fUnk4 = a_fUnk1 * 1.6f;
    TVector4 v(a_fUnk2, a_fUnk2, a_fUnk2, 1.0f);
    m_pModel0->m_vUnk20 = v;
}

void TUnk7F1F0768::Unk7F1F0B4C(const TVector4 &a_rcVec)
{
    m_pModel0->Unk7F05BEC0(a_rcVec);
    m_pModel0->Unk7F05C5A0(Unk7F1F0C58());
    m_pModel0->Unk7F05C010(1);
}

void TUnk7F1F0768::Unk7F1F0B9C()
{
    m_pModel0->Unk7F05C010(0);
}

void TUnk7F1F0768::Unk7F1F0BC4(TFLOAT a_fUnk)
{
    m_fUnk4 += a_fUnk;
    if (!(m_fUnk4 < 1.6f))
        m_fUnk4 -= 1.6f;
    m_pModel0->Unk7F05C5A0(Unk7F1F0C58());
    TMatrix44 matrix;
    m_pModel0->Unk7F05BDBC(matrix);
    matrix.Unk7F293218(lbl_801984CC * a_fUnk);
    m_pModel0->Unk7F05BBDC(matrix);
}
TFLOAT TUnk7F1F0768::Unk7F1F0C58()
{
    TFLOAT fResult;
    if (!(m_fUnk4 > 0.8f))
        fResult = m_fUnk4 * 0.85f;
    else
        fResult = (1.6f - m_fUnk4) * 0.85f;
    return fResult;
}

void TUnk7F1F0768::Unk7F1F0C98(const TVector4 &a_rcVec)
{
    m_pModel0->Unk7F05BEC0(a_rcVec);
}
