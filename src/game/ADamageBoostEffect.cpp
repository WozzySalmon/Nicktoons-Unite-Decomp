// Unit 0x7F149AF8-0x7F14A544: ADamageBoostEffect, the second pickup-effect
// helper before APickupSubquestToken (its own "bad_alloc" block at
// 0x8007F720).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/ADamageBoostEffect.h"
#include "game/AModelManager.h"
#include "toshi/TString8.h"

// The helper at fn_7F0D11F4 tests one pointer against the first word of the
// argument; the code here passes 0 and the address of a model reference.
TBOOL RefDiffers(TINT a_iUnk, TRef<class AModelInstance> *a_pRef);

extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

ADamageBoostEffect::ADamageBoostEffect()
    : m_oUnk50(1.0f, 0.05f, 30.0f)
{
    AModelManager *pManager = lbl_801958A0;
    {
        TString8 oName("DamageBoost", TNULL);
        m_oUnk8 = pManager->CreateInstance(oName);
    }
    m_oUnk8->SetUnk20(TVector4(0.33f, 0.33f, 0.33f, 1.0f));
    m_oUnk8->SetVisible(1);
    m_oUnk8->SetBlendModeAlpha();
    m_oUnk8->SetFXMaterialFlag(1);
    m_oUnk8->SetMatrix(TMatrix44::IDENTITY);
    m_oMatrix = TMatrix44::IDENTITY;
}

ADamageBoostEffect::~ADamageBoostEffect()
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

void ADamageBoostEffect::Create(const TString8 &a_rName1, const TString8 &a_rName2, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3)
{
    m_fTurnSpeed = a_fUnk1;
    m_fUnk6C = a_fUnk2;
    m_aUnk0[0] = lbl_801958A0->CreateInstance(a_rName1);
    if (a_rName2.Length() == 0)
        m_aUnk0[1] = (AModelInstance *)TNULL;
    else
        m_aUnk0[1] = lbl_801958A0->CreateInstance(a_rName2);

    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_aUnk0[i])) {
            m_aUnk0[i]->SetMatrix(TMatrix44::IDENTITY);
            m_aUnk0[i]->m_iFlags |= 0x10;
            m_aUnk0[i]->SetVisible(1);
            m_aUnk0[i]->SetBlendModeAlpha();
            m_aUnk0[i]->SetFXMaterialFlag(1);
            m_aUnk0[i]->m_vScale = TVector4(0.33f, 0.33f, 0.33f, 1.0f);
        }
    }

    m_oMatrix.RotateY2(-a_fUnk3 * lbl_801984D0);
    if (a_fUnk3 <= 0.5f) {
        TFLOAT fValue = 2.0f * (1.0f - (2.0f * a_fUnk3)) - 1.0f;
        m_oMatrix.RotateX2(fValue);
        m_oUnk50.StartAt(1, fValue);
    } else {
        TFLOAT fValue = (a_fUnk3 - 0.5f) * 4.0f - 1.0f;
        m_oMatrix.RotateX2(fValue);
        m_oUnk50.StartAt(0, fValue);
    }
}

void ADamageBoostEffect::SetVisible(TINT a_iUnk)
{
    m_oUnk8->SetVisible(a_iUnk);
    m_aUnk0[0]->SetVisible(a_iUnk);
    if (RefDiffers(0, &m_aUnk0[1]))
        m_aUnk0[1]->SetVisible(a_iUnk);
}

void ADamageBoostEffect::Update(const TMatrix44 &a_rMatrix, TFLOAT a_fScale)
{
    TFLOAT fOld = m_oUnk50.GetValue();
    m_oUnk50.Update(a_fScale);
    m_oMatrix.RotateX2(m_oUnk50.GetValue() - fOld);

    m_aUnk0[0]->AddTurn(m_fTurnSpeed * a_fScale);
    if (RefDiffers(0, &m_aUnk0[1]))
        m_aUnk0[1]->AddTurn(m_fUnk6C * a_fScale);

    TMatrix44 oMatrix = a_rMatrix;
    PlaceModels(oMatrix);
}

void ADamageBoostEffect::PlaceModels(const TMatrix44 &a_rMatrix)
{
    TMatrix44 oCopy = a_rMatrix * m_oMatrix;

    TVector4 vOffset = oCopy.AsBasisVector4(BASISVECTOR_FORWARD) * 0.3f;
    vOffset.w = 1.0f;
    TVector4 vPos = oCopy.GetTranslation() + vOffset;
    oCopy.SetTranslation(vPos);
    TVector4 &vPosition = oCopy.GetTranslation();

    m_oUnk8->SetMatrix(oCopy);
    m_aUnk0[0]->SetPosition(vPosition);
    if (RefDiffers(0, &m_aUnk0[1]))
        m_aUnk0[1]->SetPosition(vPosition);
}

void ADamageBoostEffect::UpdateBillboards()
{
    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_aUnk0[i]))
            m_aUnk0[i]->UpdateBillboard();
    }
}
