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

extern TPString8 g_strGeneratorSparks __asm__("g_strGeneratorSparks");

TDEFINE_CLASS(APropFleabossGenerator, AWorldPropStatic, 0x10000, 16);

APropFleabossGenerator::APropFleabossGenerator()
    : AWorldPropStatic(TPString8::Create(TStringPools::GetTPString8Pool(), "jw_fleabossgenerator"))
    , m_iCentreBone(-1)
    , m_oUnk13C(-0.5f, 0.0f)
    , m_oUnk150(-1.0f, 0.0f)
    , m_oUnk164(0.0f, 1.5f)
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
            g_pModelManager->DestroyInstance(pModel);
        }
        if (m_apEffects[i]) {
            m_apEffects[i]->Kill();
            m_apEffects[i] = TNULL;
        }
    }

    if (m_oUnk110) {
        AModelInstance *pModel = m_oUnk110.Get();
        m_oUnk110 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_oUnk114) {
        AModelInstance *pModel = m_oUnk114.Get();
        m_oUnk114 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_oUnk124) {
        AModelInstance *pModel = m_oUnk124.Get();
        m_oUnk124 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_oUnk128) {
        AModelInstance *pModel = m_oUnk128.Get();
        m_oUnk128 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
}

void APropFleabossGenerator::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropStatic::ProcessParams(a_pProperties);

    for (TINT i = 0; i < 3; i++) {
        if (!m_apModels[i]) {
            m_apModels[i] = g_pModelManager->CreateInstance(TString8("fx_fleabossgenimpact"));
            m_apModels[i]->SetVisible(1);
            m_apModels[i]->SetBlendModeAlpha();
            m_apModels[i]->SetMatrix(TMatrix44::IDENTITY);
        }
    }

    if (m_apModels[0])
        m_iCentreBone = m_apModels[0]->GetBone(TString8("dummy05"));

    if (!m_oUnk110) {
        m_oUnk110 = g_pModelManager->CreateInstance(TString8("fx_fleabossgencharge"));
        m_oUnk110->SetVisible(1);
        m_oUnk110->SetMatrix(TMatrix44::IDENTITY);
        m_oUnk110->SetBlendModeAlpha();
        m_oUnk110->SetUVWrap(0, 0);
        m_oUnk110->SetFXMaterialFlag(0);
    }
    if (!m_oUnk114) {
        m_oUnk114 = g_pModelManager->CreateInstance(TString8("fx_fleabossgenchargeadd"));
        m_oUnk114->SetVisible(1);
        m_oUnk114->SetMatrix(TMatrix44::IDENTITY);
        m_oUnk114->SetBlendModeAlpha();
        m_oUnk114->SetUVWrap(0, 0);
        m_oUnk114->SetFXMaterialFlag(0);
    }
    if (!m_oUnk124) {
        m_oUnk124 = g_pModelManager->CreateInstance(TString8("fx_fleabossgenglow"));
        m_oUnk124->SetVisible(1);
        m_oUnk124->SetBlendModeAlpha();
        m_oUnk124->SetMatrix(TMatrix44::IDENTITY);
        m_oUnk124->m_iFlags |= 0x10;
    }
    if (!m_oUnk128) {
        m_oUnk128 = g_pModelManager->CreateInstance(TString8("fx_fleabossgensphere"));
        m_oUnk128->SetVisible(1);
        m_oUnk128->SetBlendModeAlpha();
        m_oUnk128->SetMatrix(TMatrix44::IDENTITY);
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

    if (m_oUnk110)
        m_oUnk110->SetMatrix(GetTransform());
    if (m_oUnk114)
        m_oUnk114->SetMatrix(GetTransform());
    if (m_oUnk124)
        m_oUnk124->SetPosition(oMatrix.GetTranslation());
    if (m_oUnk128) {
        m_oUnk128->SetMatrix(GetTransform());
        m_oUnk128->SetPosition(oMatrix.GetTranslation());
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

    if (m_oUnk110) {
        ALinearPair *pUnk = &m_oUnk13C;
        pUnk->ALinearPair::Update(a_fDeltaTime);
        AModelInstance *pModel = m_oUnk110;
        pModel->SetFXMeshValues(pUnk->m_fValue1, 0, pUnk->m_fValue2, 0);
    }
    if (m_oUnk114) {
        ALinearPair *pUnk = &m_oUnk150;
        pUnk->ALinearPair::Update(a_fDeltaTime);
        AModelInstance *pModel = m_oUnk114;
        pModel->SetFXMeshValues(pUnk->m_fValue1, 0, pUnk->m_fValue2, 0);
    }
    if (m_oUnk128) {
        ALinearPair *pUnk = &m_oUnk164;
        pUnk->ALinearPair::Update(a_fDeltaTime);
        AModelInstance *pModel = m_oUnk128;
        pModel->SetFXMeshValues(pUnk->m_fValue1, 0, pUnk->m_fValue2, 0);
    }
}

void APropFleabossGenerator::PreRenderUpdate()
{
    AWorldPropStatic::PreRenderUpdate();
    if (m_oUnk124)
        m_oUnk124->UpdateBillboard();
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