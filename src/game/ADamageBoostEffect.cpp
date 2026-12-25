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

// The helper at RefDiffers tests one pointer against the first word of the
// argument; the code here passes 0 and the address of a model reference.
TBOOL RefDiffers(TINT a_iUnk, TRef<class AModelInstance> *a_pRef);

extern const TFLOAT g_fTwoPi;

ADamageBoostEffect::ADamageBoostEffect()
    : m_oSwing(1.0f, 0.05f, 30.0f)
{
    AModelManager *pManager = AModelManager::ms_pSingleton;
    {
        TString8 oName("DamageBoost", TNULL);
        m_pGlowModel = pManager->CreateInstance(oName);
    }
    m_pGlowModel->SetScale(TVector4(0.33f, 0.33f, 0.33f, 1.0f));
    m_pGlowModel->SetVisible(1);
    m_pGlowModel->SetBlendModeAlpha();
    m_pGlowModel->SetFXMaterialFlag(1);
    m_pGlowModel->SetMatrix(TMatrix44::IDENTITY);
    m_oMatrix = TMatrix44::IDENTITY;
}

ADamageBoostEffect::~ADamageBoostEffect()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_apModels[i]) {
            AModelInstance *pModel = m_apModels[i].Get();
            m_apModels[i] = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
    if (m_pGlowModel) {
        AModelInstance *pModel = m_pGlowModel.Get();
        m_pGlowModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void ADamageBoostEffect::Create(const TString8 &a_rName1, const TString8 &a_rName2, TFLOAT a_fTurnSpeed, TFLOAT a_fTurnSpeed2, TFLOAT a_fUnk3)
{
    m_fTurnSpeed = a_fTurnSpeed;
    m_fTurnSpeed2 = a_fTurnSpeed2;
    m_apModels[0] = AModelManager::ms_pSingleton->CreateInstance(a_rName1);
    if (a_rName2.Length() == 0)
        m_apModels[1] = (AModelInstance *)TNULL;
    else
        m_apModels[1] = AModelManager::ms_pSingleton->CreateInstance(a_rName2);

    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_apModels[i])) {
            m_apModels[i]->SetMatrix(TMatrix44::IDENTITY);
            m_apModels[i]->m_iFlags |= 0x10;
            m_apModels[i]->SetVisible(1);
            m_apModels[i]->SetBlendModeAlpha();
            m_apModels[i]->SetFXMaterialFlag(1);
            m_apModels[i]->m_vScale = TVector4(0.33f, 0.33f, 0.33f, 1.0f);
        }
    }

    m_oMatrix.RotateY2(-a_fUnk3 * g_fTwoPi);
    if (a_fUnk3 <= 0.5f) {
        TFLOAT fValue = 2.0f * (1.0f - (2.0f * a_fUnk3)) - 1.0f;
        m_oMatrix.RotateX2(fValue);
        m_oSwing.StartAt(1, fValue);
    } else {
        TFLOAT fValue = (a_fUnk3 - 0.5f) * 4.0f - 1.0f;
        m_oMatrix.RotateX2(fValue);
        m_oSwing.StartAt(0, fValue);
    }
}

void ADamageBoostEffect::SetVisible(TINT a_iVisible)
{
    m_pGlowModel->SetVisible(a_iVisible);
    m_apModels[0]->SetVisible(a_iVisible);
    if (RefDiffers(0, &m_apModels[1]))
        m_apModels[1]->SetVisible(a_iVisible);
}

void ADamageBoostEffect::Update(const TMatrix44 &a_rMatrix, TFLOAT a_fScale)
{
    TFLOAT fOld = m_oSwing.GetValue();
    m_oSwing.Update(a_fScale);
    m_oMatrix.RotateX2(m_oSwing.GetValue() - fOld);

    m_apModels[0]->AddTurn(m_fTurnSpeed * a_fScale);
    if (RefDiffers(0, &m_apModels[1]))
        m_apModels[1]->AddTurn(m_fTurnSpeed2 * a_fScale);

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

    m_pGlowModel->SetMatrix(oCopy);
    m_apModels[0]->SetPosition(vPosition);
    if (RefDiffers(0, &m_apModels[1]))
        m_apModels[1]->SetPosition(vPosition);
}

void ADamageBoostEffect::UpdateBillboards()
{
    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_apModels[i]))
            m_apModels[i]->UpdateBillboard();
    }
}
