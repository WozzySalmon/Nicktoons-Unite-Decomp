// Unit 0x7F14934C-0x7F149AF8: TUnk7F14934C, the first of the two
// pickup-effect helpers before APickupSubquestToken. The second
// (TUnk7F149AF8) has its own "bad_alloc" block, so it is its own file.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F14934C.h"
#include "game/TUnk7F05EF50.h"
#include "toshi/TString8.h"

// The helper at fn_7F0D11F4 tests one pointer against the first word of the
// argument; the code here passes 0 and the address of a model reference.
TBOOL Unk7F0D11F4(TINT a_iUnk, TRef<class AModelInstance> *a_pRef);

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

TUnk7F14934C::TUnk7F14934C()
{
    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 oName("powerupsmall", TNULL);
        m_oUnk8 = pManager->Unk7F05F25C(oName);
    }
    TVector4 oColour(1.0f, 1.0f, 1.0f, 1.0f);
    m_oUnk8->SetUnk20(oColour);
    m_oUnk8->Unk7F05C010(1);
    m_oUnk8->Unk7F05C808();
    m_oUnk8->Unk7F05CD80(1);
    m_oUnk8->Unk7F05BBDC(TMatrix44::IDENTITY);
}

TUnk7F14934C::~TUnk7F14934C()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aUnk0[i]) {
            AModelInstance *pModel = m_aUnk0[i].Get();
            m_aUnk0[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
    if (m_oUnk8) {
        AModelInstance *pModel = m_oUnk8.Get();
        m_oUnk8 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void TUnk7F14934C::Unk7F1496F0(const TString8 &a_rName1, const TString8 &a_rName2, TFLOAT a_fUnkC, TFLOAT a_fUnk10)
{
    m_fUnkC = a_fUnkC;
    m_fUnk10 = a_fUnk10;
    m_aUnk0[0] = lbl_801958A0->Unk7F05F25C(a_rName1);
    if (a_rName2.Length() == 0)
        m_aUnk0[1] = (AModelInstance *)TNULL;
    else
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
