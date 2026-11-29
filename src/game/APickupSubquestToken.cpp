// Unit 0x7F14934C-0x7F14A7A4: two pickup-effect helpers and
// APickupSubquestToken.

#include <new>
#include "game/TUnk7F14934C.h"
#include "game/TUnk7F149AF8.h"
#include "game/TUnk7F05EF50.h"
#include "game/APickupSubquestToken.h"
#include "toshi/TString8.h"

// The helper at fn_7F0D11F4 tests one pointer against the first word of the
// argument; the code here passes 0 and the address of a model reference.
TBOOL Unk7F0D11F4(TINT a_iUnk, TRef<class AModelInstance> *a_pRef) __asm__("fn_7F0D11F4");

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TUnk7F14934C::TUnk7F14934C()
{
    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 oName("powerupsmall", TNULL);
        m_oUnk8 = pManager->Unk7F05F25C(oName);
    }
    TVector4 oColour(1.0f, 1.0f, 1.0f, 1.0f);
    m_oUnk8->m_vUnk20 = oColour;
    m_oUnk8->Unk7F05C010(1);
    m_oUnk8->Unk7F05C808();
    m_oUnk8->Unk7F05CD80(1);
    m_oUnk8->Unk7F05BBDC(TMatrix44::IDENTITY);
}

TUnk7F14934C::~TUnk7F14934C()
{
    TRef<AModelInstance> *pRef = m_aUnk0;
    TRef<AModelInstance> *pEnd = m_aUnk0 + 1;
    do {
        AModelInstance *pModel = pRef->Get();
        *pRef = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    } while (++pRef <= pEnd);
    AModelInstance *pModel = m_oUnk8;
    m_oUnk8 = TNULL;
    lbl_801958A0->Unk7F05F410(pModel);
}

void TUnk7F14934C::Unk7F1496F0(const TString8 &a_rName1, const TString8 &a_rName2, TFLOAT a_fUnkC, TFLOAT a_fUnk10)
{
    m_fUnkC = a_fUnkC;
    m_fUnk10 = a_fUnk10;
    m_aUnk0[0] = lbl_801958A0->Unk7F05F25C(a_rName1);
    if (a_rName2.Length() != 0)
        m_aUnk0[1] = lbl_801958A0->Unk7F05F25C(a_rName2);

    for (TINT i = 0; i < 2; i++) {
        if (Unk7F0D11F4(0, &m_aUnk0[i])) {
            m_aUnk0[i]->Unk7F05BBDC(TMatrix44::IDENTITY);
            m_aUnk0[i]->m_uiUnk14 |= 0x10;
            m_aUnk0[i]->Unk7F05C010(1);
            m_aUnk0[i]->Unk7F05C808();
            m_aUnk0[i]->Unk7F05CD80(1);
            m_aUnk0[i]->m_vUnk20 = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
}

void TUnk7F14934C::Unk7F1498F4(TINT a_iUnk)
{
    m_oUnk8->Unk7F05C010(a_iUnk);
    m_aUnk0[0]->Unk7F05C010(a_iUnk);
    if (Unk7F0D11F4(0, &m_aUnk0[1]))
        m_aUnk0[1]->Unk7F05C010(a_iUnk);
}

void TUnk7F14934C::Unk7F149954(const TMatrix44 &a_rMatrix, TFLOAT a_fScale)
{
    m_aUnk0[0]->Unk7F05D520(m_fUnkC * a_fScale);
    if (Unk7F0D11F4(0, &m_aUnk0[1]))
        m_aUnk0[1]->Unk7F05D520(m_fUnk10 * a_fScale);

    TMatrix44 oMatrix = a_rMatrix;
    Unk7F149A38(oMatrix);
}

void TUnk7F14934C::Unk7F149A38(const TMatrix44 &a_rMatrix)
{
    m_oUnk8->Unk7F05BBDC(a_rMatrix);
    m_aUnk0[0]->Unk7F05BEC0(a_rMatrix.GetTranslation());
    if (Unk7F0D11F4(0, &m_aUnk0[1]))
        m_aUnk0[1]->Unk7F05BEC0(a_rMatrix.GetTranslation());
}

void TUnk7F14934C::Unk7F149A98()
{
    for (TINT i = 0; i < 2; i++) {
        if (Unk7F0D11F4(0, &m_aUnk0[i]))
            m_aUnk0[i]->Unk7F05D8B4();
    }
}

TUnk7F149AF8::TUnk7F149AF8()
    : m_oUnk50(1.0f, 0.05f, 30.0f)
{
    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 oName("DamageBoost", TNULL);
        m_oUnk8 = pManager->Unk7F05F25C(oName);
    }
    m_oUnk8->m_vUnk20 = TVector4(0.33f, 0.33f, 0.33f, 1.0f);
    m_oUnk8->Unk7F05C010(1);
    m_oUnk8->Unk7F05C808();
    m_oUnk8->Unk7F05CD80(1);
    m_oUnk8->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_oMatrix = TMatrix44::IDENTITY;
}

TUnk7F149AF8::~TUnk7F149AF8()
{
    TRef<AModelInstance> *pRef = m_aUnk0;
    TRef<AModelInstance> *pEnd = m_aUnk0 + 1;
    do {
        AModelInstance *pModel = pRef->Get();
        *pRef = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    } while (++pRef <= pEnd);
    AModelInstance *pModel = m_oUnk8;
    m_oUnk8 = TNULL;
    lbl_801958A0->Unk7F05F410(pModel);
}

void TUnk7F149AF8::Unk7F149F30(const TString8 &a_rName1, const TString8 &a_rName2, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3)
{
    m_oUnk50.m_fUnk18 = a_fUnk1;
    m_oUnk50.m_fUnk1C = a_fUnk2;
    m_aUnk0[0] = lbl_801958A0->Unk7F05F25C(a_rName1);
    if (a_rName2.Length() != 0)
        m_aUnk0[1] = lbl_801958A0->Unk7F05F25C(a_rName2);

    for (TINT i = 0; i < 2; i++) {
        if (Unk7F0D11F4(0, &m_aUnk0[i])) {
            m_aUnk0[i]->Unk7F05BBDC(TMatrix44::IDENTITY);
            m_aUnk0[i]->m_uiUnk14 |= 0x10;
            m_aUnk0[i]->Unk7F05C010(1);
            m_aUnk0[i]->Unk7F05C808();
            m_aUnk0[i]->Unk7F05CD80(1);
            m_aUnk0[i]->m_vUnk20 = TVector4(0.33f, 0.33f, 0.33f, 1.0f);
        }
    }

    m_oMatrix.Unk7F2932B8(-a_fUnk3);
    TFLOAT fValue;
    if (!(a_fUnk3 > 0.5f)) {
        fValue = 2.0f * (1.0f - (2.0f * a_fUnk3)) - 1.0f;
        m_oMatrix.Unk7F293218(fValue);
        m_oUnk50.Unk7F1E6D0C(1, fValue);
    } else {
        fValue = (a_fUnk3 - 0.5f) * 4.0f - 1.0f;
        m_oMatrix.Unk7F293218(fValue);
        m_oUnk50.Unk7F1E6D0C(0, fValue);
    }
}

void TUnk7F149AF8::Unk7F14A1F0(TINT a_iUnk)
{
    m_oUnk8->Unk7F05C010(a_iUnk);
    m_aUnk0[0]->Unk7F05C010(a_iUnk);
    if (Unk7F0D11F4(0, &m_aUnk0[1]))
        m_aUnk0[1]->Unk7F05C010(a_iUnk);
}

void TUnk7F149AF8::Unk7F14A250(const TMatrix44 &a_rMatrix, TFLOAT a_fScale)
{
    TFLOAT fOld = m_oUnk50.m_fUnk8;
    m_oUnk50.Unk7F1E6DA4(a_fScale);
    m_oMatrix.Unk7F293218(m_oUnk50.m_fUnk8 - fOld);

    m_aUnk0[0]->Unk7F05D520(m_oUnk50.m_fUnk18 * a_fScale);
    if (Unk7F0D11F4(0, &m_aUnk0[1]))
        m_aUnk0[1]->Unk7F05D520(m_oUnk50.m_fUnk1C * a_fScale);

    TMatrix44 oMatrix = a_rMatrix;
    Unk7F14A35C(oMatrix);
}

void TUnk7F149AF8::Unk7F14A35C(const TMatrix44 &a_rMatrix)
{
    TMatrix44 oCopy;
    TMatrix44 oMatrix;
    oMatrix.Multiply(a_rMatrix, m_oMatrix);
    oCopy = oMatrix;

    TVector4 &vOffset = oMatrix.AsBasisVector4(BASISVECTOR_UP);
    vOffset.Multiply(oCopy.AsBasisVector4(BASISVECTOR_FORWARD), 0.3f);
    TVector4 &vPosition = oCopy.GetTranslation();
    vPosition = vPosition + vOffset;
    vPosition.w = 1.0f;

    m_oUnk8->Unk7F05BBDC(oCopy);
    m_aUnk0[0]->Unk7F05BEC0(vPosition);
    if (Unk7F0D11F4(0, &m_aUnk0[1]))
        m_aUnk0[1]->Unk7F05BEC0(vPosition);
}

void TUnk7F149AF8::Unk7F14A4E4()
{
    for (TINT i = 0; i < 2; i++) {
        if (Unk7F0D11F4(0, &m_aUnk0[i]))
            m_aUnk0[i]->Unk7F05D8B4();
    }
}

TDEFINE_CLASS(APickupSubquestToken, APickupSolid, 0x10000, 16);

APickupSubquestToken::APickupSubquestToken()
    : APickupSolid(0x7B, TString8("jw_spanna", TNULL), 0.0f)
{
}
