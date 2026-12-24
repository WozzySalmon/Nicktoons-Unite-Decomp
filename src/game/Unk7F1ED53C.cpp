// Unit 0x7F1ED53C-0x7F1EDF54: TUnk7F1ED53C, the base of the shield effects
// (include/game/TUnk7F1ED53C.h): two "fx_shieldflash" models that flash and
// grow around a point.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F1ED53C.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F05EF50.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");

TUnk7F1ED53C::TUnk7F1ED53C(const TString8 &a_rName, TFLOAT a_fUnk)
    : m_fUnk4(0.0f), m_iUnk8(0), m_iUnkC(-1), m_iUnk14(0), m_fUnk30(a_fUnk)
{
    m_refModel0 = lbl_801958A0->Unk7F05F25C(a_rName);
    m_refModel0->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_refModel0->Unk7F05C010(0);
    m_refModel0->Unk7F05C808();
    m_refModel0->m_vUnk20 = TVector4(a_fUnk, a_fUnk, a_fUnk, 1.0f);
    m_refModel10 = lbl_801958A0->Unk7F05F25C(TString8("fx_shieldflash", 0));
    m_refModel10->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_refModel10->Unk7F05C010(0);
    m_refModel10->Unk7F05C808();
}

TUnk7F1ED53C::~TUnk7F1ED53C()
{
    AModelInstance *pModel10 = m_refModel10.Get();
    if (pModel10) {
        m_refModel10 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel10);
    }
    AModelInstance *pModel0 = m_refModel0.Get();
    if (pModel0) {
        m_refModel0 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel0);
    }
}

void TUnk7F1ED53C::Unk7F1ED944(const TVector4 &a_rcPosition)
{
    m_refModel0->Unk7F05BEC0(a_rcPosition);
    m_refModel10->Unk7F05BEC0(a_rcPosition + m_vec20);
}

void TUnk7F1ED53C::Unk7F1ED9E0(const TVector4 &a_rcPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    TVector4 vDir = *a_pUnk;
    vDir.Substract(a_rcPosition);
    vDir.Normalise();
    vDir.w = 1.0f;
    TMatrix44 mTransform;
    mTransform.SetTranslation(a_rcPosition);
    if (!(TMath::Abs(TVector4::DotProduct3(vDir, TVector4::VEC_NEGY)) <= 0.9f))
        mTransform.Unk7F2933F8(vDir, TVector4::VEC_POSZ);
    else
        mTransform.Unk7F2933F8(vDir, TVector4::VEC_NEGY);
    m_refModel0->Unk7F05BBDC(mTransform);
    m_refModel0->Unk7F05C010(1);
    m_refModel0->Unk7F05C5A0(0.0f);
    m_vec20 = (vDir * m_fUnk30) * 0.775f;
    mTransform.SetTranslation(a_rcPosition + m_vec20);
    m_refModel10->Unk7F05BBDC(mTransform);
    m_refModel10->Unk7F05C010(1);
    m_refModel10->Unk7F05C5A0(0.0f);
    m_iUnk8 = 1;
    m_iUnk14 = (TINT)a_pUnk2;
    m_fUnk4 = 0.75f;
    if (m_iUnkC != -1)
        ASoundManager::ms_pSingleton->Unk7F03CE84(m_iUnkC, a_pUnk->AsVector3(), -1.0f);
}

void TUnk7F1ED53C::Unk7F1EDC80()
{
    m_iUnk8 = 0;
    m_iUnk14 = 0;
    m_refModel0->Unk7F05C010(0);
    m_refModel10->Unk7F05C010(0);
    m_fUnk4 = 0.0f;
}

void TUnk7F1ED53C::Unk7F1EDCD8(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk4 <= 0.0f)) {
        m_fUnk4 -= a_fDeltaTime;
        if (!(m_fUnk4 > 0.0f)) {
            TUnk7F1ED53C::Unk7F1EDC80();
            return;
        }
        TFLOAT fAlpha;
        if (!(m_fUnk4 < 0.675f))
            fAlpha = 1.0f - (m_fUnk4 - 0.675f) * 13.333336f;
        else if (!(m_fUnk4 < 0.5025f))
            fAlpha = 1.0f;
        else
            fAlpha = m_fUnk4 * 1.9900497f;
        m_refModel0->Unk7F05C5A0(fAlpha);
        m_refModel10->Unk7F05C5A0(fAlpha);
        TFLOAT fScale;
        if (!(m_fUnk4 < 0.5025f))
            fScale = (1.0f - (m_fUnk4 - 0.5025f) * 4.040404f) * 1.5f + 1.0f;
        else
            fScale = m_fUnk4 * 1.7910447f + 1.6f;
        fScale *= m_fUnk30;
        m_refModel10->m_vUnk20 = TVector4(fScale, fScale, fScale, 1.0f);
        TMatrix44 mTransform;
        m_refModel10->Unk7F05BDBC(mTransform);
        TFLOAT fTurn = a_fDeltaTime * 0.25f;
        mTransform.Unk7F293358(lbl_801984C8 * fTurn);
        m_refModel10->Unk7F05BBDC(mTransform);
    }
}

TFLOAT TUnk7F1ED53C::Unk7F1EDE8C()
{
    TFLOAT fResult;
    if (!(m_fUnk4 > 0.0f))
        fResult = 0.5f;
    else if (!(m_fUnk4 < 0.5025f))
        fResult = (1.0f - (m_fUnk4 - 0.5025f) * 4.040404f) * 0.5f + 0.5f;
    else
        fResult = m_fUnk4 * 0.99502486f + 0.5f;
    return fResult;
}

void TUnk7F1ED53C::Unk7F1EDF00(TFLOAT a_fUnk)
{
    m_fUnk30 = a_fUnk;
    m_refModel0->m_vUnk20 = TVector4(a_fUnk, a_fUnk, a_fUnk, 1.0f);
}
