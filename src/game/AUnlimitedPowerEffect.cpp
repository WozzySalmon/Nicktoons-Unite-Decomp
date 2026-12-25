// Unit 0x7F14934C-0x7F149AF8: AUnlimitedPowerEffect, the first of the two
// pickup-effect helpers before APickupSubquestToken. The second
// (ADamageBoostEffect) has its own "bad_alloc" block, so it is its own file.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/AUnlimitedPowerEffect.h"
#include "game/AModelManager.h"
#include "toshi/TString8.h"

// The helper at fn_7F0D11F4 tests one pointer against the first word of the
// argument; the code here passes 0 and the address of a model reference.
TBOOL RefDiffers(TINT a_iUnk, TRef<class AModelInstance> *a_pRef);

extern AModelManager *g_pModelManager __asm__("g_pModelManager");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

AUnlimitedPowerEffect::AUnlimitedPowerEffect()
{
    AModelManager *pManager = g_pModelManager;
    {
        TString8 oName("powerupsmall", TNULL);
        m_pGlowModel = pManager->CreateInstance(oName);
    }
    TVector4 oColour(1.0f, 1.0f, 1.0f, 1.0f);
    m_pGlowModel->SetScale(oColour);
    m_pGlowModel->SetVisible(1);
    m_pGlowModel->SetBlendModeAlpha();
    m_pGlowModel->SetFXMaterialFlag(1);
    m_pGlowModel->SetMatrix(TMatrix44::IDENTITY);
}

AUnlimitedPowerEffect::~AUnlimitedPowerEffect()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_apModels[i]) {
            AModelInstance *pModel = m_apModels[i].Get();
            m_apModels[i] = TNULL;
            g_pModelManager->DestroyInstance(pModel);
        }
    }
    if (m_pGlowModel) {
        AModelInstance *pModel = m_pGlowModel.Get();
        m_pGlowModel = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
}

void AUnlimitedPowerEffect::Create(const TString8 &a_rName1, const TString8 &a_rName2, TFLOAT a_fUnkC, TFLOAT a_fUnk10)
{
    m_fTurnSpeed1 = a_fUnkC;
    m_fTurnSpeed2 = a_fUnk10;
    m_apModels[0] = g_pModelManager->CreateInstance(a_rName1);
    if (a_rName2.Length() == 0)
        m_apModels[1] = (AModelInstance *)TNULL;
    else
        m_apModels[1] = g_pModelManager->CreateInstance(a_rName2);

    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_apModels[i])) {
            m_apModels[i]->SetMatrix(TMatrix44::IDENTITY);
            m_apModels[i]->m_iFlags |= 0x10;
            m_apModels[i]->SetVisible(1);
            m_apModels[i]->SetBlendModeAlpha();
            m_apModels[i]->SetFXMaterialFlag(1);
            m_apModels[i]->m_vScale = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
}

void AUnlimitedPowerEffect::SetVisible(TINT a_iUnk)
{
    m_pGlowModel->SetVisible(a_iUnk);
    m_apModels[0]->SetVisible(a_iUnk);
    if (RefDiffers(0, &m_apModels[1]))
        m_apModels[1]->SetVisible(a_iUnk);
}

void AUnlimitedPowerEffect::Update(const TMatrix44 &a_rMatrix, TFLOAT a_fScale)
{
    m_apModels[0]->AddTurn(m_fTurnSpeed1 * a_fScale);
    if (RefDiffers(0, &m_apModels[1]))
        m_apModels[1]->AddTurn(m_fTurnSpeed2 * a_fScale);

    TMatrix44 oMatrix = a_rMatrix;
    PlaceModels(oMatrix);
}

void AUnlimitedPowerEffect::PlaceModels(const TMatrix44 &a_rMatrix)
{
    m_pGlowModel->SetMatrix(a_rMatrix);
    m_apModels[0]->SetPosition(a_rMatrix.GetTranslation());
    if (RefDiffers(0, &m_apModels[1]))
        m_apModels[1]->SetPosition(a_rMatrix.GetTranslation());
}

void AUnlimitedPowerEffect::UpdateBillboards()
{
    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_apModels[i]))
            m_apModels[i]->UpdateBillboard();
    }
}
