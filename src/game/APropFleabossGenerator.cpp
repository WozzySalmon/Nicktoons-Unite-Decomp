// Unit 0x7F12B05C-0x7F12C2EC: APropFleabossGenerator
// (include/game/APropFleabossGenerator.h).

#include <new>
// The original's .rodata has TRenderName's "[ERROR]" string and the two
// TTextureFactory HAL names after "bad_alloc", with no code here using them.
#include "toshi/TTextureFactory.h"
#include "game/APropFleabossGenerator.h"
#include "game/ARandom.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AModelManager.h"

extern TPString8 g_strGeneratorSparks;

TDEFINE_CLASS(APropFleabossGenerator, AWorldPropStatic, 0x10000, 16);

APropFleabossGenerator::APropFleabossGenerator()
    : AWorldPropStatic(TPString8::Create(TStringPools::GetTPString8Pool(), "jw_fleabossgenerator"))
    , m_iCentreBone(-1)
    , m_oChargeScroll1(-0.5f, 0.0f)
    , m_oChargeScroll2(-1.0f, 0.0f)
    , m_oGlowScroll(0.0f, 1.5f)
    , m_fFlickerTime(0.0f)
{
    TString8 strName;
    for (TINT i = 0; i < 4; i++) {
        strName.Format("dummy0%d", i + 1);
        AStaticMesh *pD0 = &m_oStaticMesh;
        m_aiDummyBones[i] = pD0->m_pModelInstance->GetBone(strName);
    }

    for (TINT i = 3; i > 0; i--)
        m_apEffects[i - 1] = TNULL;
}

APropFleabossGenerator::~APropFleabossGenerator()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_apModels[i]) {
            AModelInstance *pModel = m_apModels[i].Get();
            m_apModels[i] = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
        if (m_apEffects[i]) {
            m_apEffects[i]->Kill();
            m_apEffects[i] = TNULL;
        }
    }

    if (m_oChargeModel1) {
        AModelInstance *pModel = m_oChargeModel1.Get();
        m_oChargeModel1 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_oChargeModel2) {
        AModelInstance *pModel = m_oChargeModel2.Get();
        m_oChargeModel2 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_oGlowModel1) {
        AModelInstance *pModel = m_oGlowModel1.Get();
        m_oGlowModel1 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_oGlowModel2) {
        AModelInstance *pModel = m_oGlowModel2.Get();
        m_oGlowModel2 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void APropFleabossGenerator::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropStatic::ProcessParams(a_pProperties);

    for (TINT i = 0; i < 3; i++) {
        if (!m_apModels[i]) {
            m_apModels[i] = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_fleabossgenimpact"));
            m_apModels[i]->SetVisible(1);
            m_apModels[i]->SetBlendModeAlpha();
            m_apModels[i]->SetMatrix(TMatrix44::IDENTITY);
        }
    }

    if (m_apModels[0])
        m_iCentreBone = m_apModels[0]->GetBone(TString8("dummy05"));

    if (!m_oChargeModel1) {
        m_oChargeModel1 = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_fleabossgencharge"));
        m_oChargeModel1->SetVisible(1);
        m_oChargeModel1->SetMatrix(TMatrix44::IDENTITY);
        m_oChargeModel1->SetBlendModeAlpha();
        m_oChargeModel1->SetUVWrap(0, 0);
        m_oChargeModel1->SetFXMaterialFlag(0);
    }
    if (!m_oChargeModel2) {
        m_oChargeModel2 = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_fleabossgenchargeadd"));
        m_oChargeModel2->SetVisible(1);
        m_oChargeModel2->SetMatrix(TMatrix44::IDENTITY);
        m_oChargeModel2->SetBlendModeAlpha();
        m_oChargeModel2->SetUVWrap(0, 0);
        m_oChargeModel2->SetFXMaterialFlag(0);
    }
    if (!m_oGlowModel1) {
        m_oGlowModel1 = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_fleabossgenglow"));
        m_oGlowModel1->SetVisible(1);
        m_oGlowModel1->SetBlendModeAlpha();
        m_oGlowModel1->SetMatrix(TMatrix44::IDENTITY);
        m_oGlowModel1->m_iFlags |= 0x10;
    }
    if (!m_oGlowModel2) {
        m_oGlowModel2 = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_fleabossgensphere"));
        m_oGlowModel2->SetVisible(1);
        m_oGlowModel2->SetBlendModeAlpha();
        m_oGlowModel2->SetMatrix(TMatrix44::IDENTITY);
    }

    SetHalfSize(TVector4(1.7f, 2.8f, 1.7f));
    UpdateRadius();
}

void APropFleabossGenerator::PostCreate()
{
    TINT i;
    {
        AModelInstance *pOwnerModel = m_oStaticMesh.m_pModelInstance;
        TMatrix44 oTransform = GetTransform();
        pOwnerModel->SetMatrix(oTransform);
    }
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    i = 0;
    AStaticMesh *pD0 = &m_oStaticMesh;

    for (; i < 3; i++) {
        if (m_apModels[i]) {
            pD0->m_pModelInstance->GetBoneMatrix(m_aiDummyBones[i + 1], oMatrix);
            m_apModels[i]->SetMatrix(oMatrix);
        }
    }
    oMatrix.Identity();
    pD0->m_pModelInstance->GetBoneMatrix(m_aiDummyBones[0], oMatrix);

    if (m_oChargeModel1)
        m_oChargeModel1->SetMatrix(GetTransform());
    if (m_oChargeModel2)
        m_oChargeModel2->SetMatrix(GetTransform());
    if (m_oGlowModel1)
        m_oGlowModel1->SetPosition(oMatrix.GetTranslation());
    if (m_oGlowModel2) {
        m_oGlowModel2->SetMatrix(GetTransform());
        m_oGlowModel2->SetPosition(oMatrix.GetTranslation());
    }
}

void APropFleabossGenerator::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropStatic::Tick(a_fDeltaTime);

    m_fFlickerTime += a_fDeltaTime;
    if (m_fFlickerTime >= 0.05f) {
        TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
        for (TINT i = 0; i < 3; i++) {
            if (m_apModels[i]) {
                TFLOAT fValue = pRandom->GetFloatMinMax(0.75f, 1.0f);
                m_apModels[i]->SetOpacity(fValue);
            }
        }
        m_fFlickerTime = 0.0f;
    }

    if (m_oChargeModel1) {
        ALinearPair *pUnk = &m_oChargeScroll1;
        pUnk->ALinearPair::Update(a_fDeltaTime);
        AModelInstance *pModel = m_oChargeModel1;
        pModel->SetFXMeshValues(pUnk->m_fValue1, 0, pUnk->m_fValue2, 0);
    }
    if (m_oChargeModel2) {
        ALinearPair *pUnk = &m_oChargeScroll2;
        pUnk->ALinearPair::Update(a_fDeltaTime);
        AModelInstance *pModel = m_oChargeModel2;
        pModel->SetFXMeshValues(pUnk->m_fValue1, 0, pUnk->m_fValue2, 0);
    }
    if (m_oGlowModel2) {
        ALinearPair *pUnk = &m_oGlowScroll;
        pUnk->ALinearPair::Update(a_fDeltaTime);
        AModelInstance *pModel = m_oGlowModel2;
        pModel->SetFXMeshValues(pUnk->m_fValue1, 0, pUnk->m_fValue2, 0);
    }
}

void APropFleabossGenerator::PreRenderUpdate()
{
    AWorldPropStatic::PreRenderUpdate();
    if (m_oGlowModel1)
        m_oGlowModel1->UpdateBillboard();
}

void APropFleabossGenerator::OnVisibilityChanged(TBOOL a_bOn)
{
    if (a_bOn == 1) {
        for (TINT i = 0; i < 3; i++) {
            if (m_apModels[i] && !m_apEffects[i]) {
                TMatrix44 oMatrix;
                m_apModels[i]->GetBoneMatrix(m_iCentreBone, oMatrix);
                TVector4 vUnk = oMatrix.GetTranslation();
                vUnk.w = 1.0f;
                TVector4 vDir = oMatrix.AsBasisVector4(BASISVECTOR_UP);
                vDir.Negate3();
                vDir.w = 1.0f;
                m_apEffects[i] = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(g_strGeneratorSparks, vUnk, vDir, 1);
            }
        }
        return;
    }

    for (TINT i = 0; i < 3; i++) {
        if (m_apEffects[i]) {
            m_apEffects[i]->StopEmitting(0, 1);
            m_apEffects[i] = TNULL;
        }
    }
}
