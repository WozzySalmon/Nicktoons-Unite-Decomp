// Unit 0x7F14934C-0x7F149AF8: TUnk7F14934C, the first of the two
// pickup-effect helpers before APickupSubquestToken. The second
// (TUnk7F149AF8) has its own "bad_alloc" block, so it is its own file.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F14934C.h"
#include "game/AModelManager.h"
#include "toshi/TString8.h"

// The helper at fn_7F0D11F4 tests one pointer against the first word of the
// argument; the code here passes 0 and the address of a model reference.
TBOOL RefDiffers(TINT a_iUnk, TRef<class AModelInstance> *a_pRef);

extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

TUnk7F14934C::TUnk7F14934C()
{
    AModelManager *pManager = lbl_801958A0;
    {
        TString8 oName("powerupsmall", TNULL);
        m_oUnk8 = pManager->CreateInstance(oName);
    }
    TVector4 oColour(1.0f, 1.0f, 1.0f, 1.0f);
    m_oUnk8->SetUnk20(oColour);
    m_oUnk8->SetVisible(1);
    m_oUnk8->SetBlendModeAlpha();
    m_oUnk8->SetFXMaterialFlag(1);
    m_oUnk8->SetMatrix(TMatrix44::IDENTITY);
}

TUnk7F14934C::~TUnk7F14934C()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aUnk0[i]) {
            AModelInstance *pModel = m_aUnk0[i].Get();
            m_aUnk0[i] = TNULL;
            lbl_801958A0->DestroyInstance(pModel);
        }
    }
    if (m_oUnk8) {
        AModelInstance *pModel = m_oUnk8.Get();
        m_oUnk8 = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
}

void TUnk7F14934C::Create(const TString8 &a_rName1, const TString8 &a_rName2, TFLOAT a_fUnkC, TFLOAT a_fUnk10)
{
    m_fUnkC = a_fUnkC;
    m_fUnk10 = a_fUnk10;
    m_aUnk0[0] = lbl_801958A0->CreateInstance(a_rName1);
    if (a_rName2.Length() == 0)
        m_aUnk0[1] = (AModelInstance *)TNULL;
    else
        m_aUnk0[1] = lbl_801958A0->CreateInstance(a_rName2);

    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_aUnk0[i])) {
            m_aUnk0[i]->SetMatrix(TMatrix44::IDENTITY);
            m_aUnk0[i]->m_uiUnk14 |= 0x10;
            m_aUnk0[i]->SetVisible(1);
            m_aUnk0[i]->SetBlendModeAlpha();
            m_aUnk0[i]->SetFXMaterialFlag(1);
            m_aUnk0[i]->m_vUnk20 = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
}

void TUnk7F14934C::SetVisible(TINT a_iUnk)
{
    m_oUnk8->SetVisible(a_iUnk);
    m_aUnk0[0]->SetVisible(a_iUnk);
    if (RefDiffers(0, &m_aUnk0[1]))
        m_aUnk0[1]->SetVisible(a_iUnk);
}

void TUnk7F14934C::Update(const TMatrix44 &a_rMatrix, TFLOAT a_fScale)
{
    m_aUnk0[0]->AddTurn(m_fUnkC * a_fScale);
    if (RefDiffers(0, &m_aUnk0[1]))
        m_aUnk0[1]->AddTurn(m_fUnk10 * a_fScale);

    TMatrix44 oMatrix = a_rMatrix;
    PlaceModels(oMatrix);
}

void TUnk7F14934C::PlaceModels(const TMatrix44 &a_rMatrix)
{
    m_oUnk8->SetMatrix(a_rMatrix);
    m_aUnk0[0]->SetPosition(a_rMatrix.GetTranslation());
    if (RefDiffers(0, &m_aUnk0[1]))
        m_aUnk0[1]->SetPosition(a_rMatrix.GetTranslation());
}

void TUnk7F14934C::UpdateBillboards()
{
    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_aUnk0[i]))
            m_aUnk0[i]->UpdateBillboard();
    }
}
