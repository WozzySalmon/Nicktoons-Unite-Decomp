// Unit 0x7F14746C-0x7F147AEC: APickupSmall and the small model helper its
// mega pickup uses. Both classes are declared in include/game/.

#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/APickupSphere.h"
#include "game/APickupSmall.h"
#include "game/TUnk7F14746C.h"

extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");
static const TFLOAT s_aAPickupSmallInterpTable[] = { 0.25f, 0.2f };

TDEFINE_CLASS_NORUNTIME(APickupSmall, APickupSphere, 0x10000, 1);

TUnk7F14746C::TUnk7F14746C() { m_refModel = TNULL; }

TUnk7F14746C::~TUnk7F14746C()
{
    AModelInstance *pModel = m_refModel;
    m_refModel = TNULL;
    lbl_801958A0->Unk7F05F410(pModel);
}

void TUnk7F14746C::Unk7F1475A4(const TString8 &a_rName, TUnk7F059C10 *a_pUnk, TINT a_iBone, TFLOAT a_fUnk)
{
    m_pUnk04 = a_pUnk;
    m_iUnk08 = a_iBone;
    m_fUnk0C = a_fUnk;
    m_refModel = lbl_801958A0->Unk7F05F25C(a_rName);
    m_refModel->Unk7F05C010(1);
    m_refModel->Unk7F05C808();
    m_refModel->Unk7F05CD80(1);
    Unk7F147674();
}

void TUnk7F14746C::Unk7F147674()
{
    TMatrix44 oMatrix;
    m_pUnk04->Unk7F059C54(m_iUnk08, oMatrix);
    m_refModel->Unk7F05BBDC(oMatrix);
}

void TUnk7F14746C::Unk7F1476B8(TINT a_iShow)
{
    m_refModel->Unk7F05C010(a_iShow);
}

void TUnk7F14746C::Unk7F1476DC(TFLOAT a_fUnk)
{
    Unk7F147674();
    TFLOAT fValue = a_fUnk + m_fUnk0C;
    TFLOAT fTwo = 2.0f;
    if (!(fValue <= fTwo))
        fValue -= fTwo;
    TFLOAT fOne = 1.0f;
    TFLOAT fScale = 0.85f;
    if (fValue >= fOne)
        fValue = fValue * fScale + (0.15f - fOne * fScale);
    else
        fValue = (fOne - fValue) * fScale + 0.15f;
    m_refModel->Unk7F05C5A0(fValue);
}

APickupSmall::APickupSmall(TINT a_iUnk, const TString8 &a_rName, const TString8 &a_rName2,
                           const TString8 &a_rName3, const TVector4 &a_rVector,
                           TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
    : APickupSphere(a_iUnk, a_rName, a_rName2, a_rName3, a_rVector, a_f1, a_f2, a_f3, 0.67f,
                    0.125f * lbl_801984D0, -0.125f * lbl_801984D0,
                    0.1f * lbl_801984D0, -0.12f * lbl_801984D0)
{
    m_fUnk240 = 0.0f;
    TVector4 oVec(0.0f, 0.0f, 0.0f, 1.0f);
    m_oUnkD0.m_pUnk2C->Unk7F05D2F0(oVec);
}

void APickupSmall::Unk7F082B5C(TFLOAT a_fUnk)
{
    if (m_iUnk158 != 0)
        return;
    if (!(m_ucUnkB8 & 0x10) && m_iUnk130 != 2 && m_iUnk130 != 4)
        return;

    APickupSphere::Unk7F082B5C(a_fUnk);

    m_fUnk240 += a_fUnk;
    if (!(m_fUnk240 < 2.0f)) {
        do {
            m_fUnk240 -= 2.0f;
        } while (m_fUnk240 >= 2.0f);
    }

    m_aUnk180[0]->Unk7F05C5A0(Unk7F147968(0, m_fUnk240));

    TFLOAT fValue = m_fUnk240 + 0.5f;
    if (!(fValue < 2.0f)) {
        do {
            fValue -= 2.0f;
        } while (fValue >= 2.0f);
    }
    m_aUnk180[1]->Unk7F05C5A0(Unk7F147968(1, fValue));
}

TFLOAT APickupSmall::Unk7F147968(TINT a_iIndex, TFLOAT a_fValue)
{
    TFLOAT fOne = 1.0f;
    if (fOne >= a_fValue)
        return (fOne - s_aAPickupSmallInterpTable[a_iIndex]) * (fOne - a_fValue) + s_aAPickupSmallInterpTable[a_iIndex];
    return (fOne - s_aAPickupSmallInterpTable[a_iIndex]) * (a_fValue - fOne) + s_aAPickupSmallInterpTable[a_iIndex];
}
