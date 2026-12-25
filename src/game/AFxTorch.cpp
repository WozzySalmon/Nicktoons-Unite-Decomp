// Unit 0x7F122D24-0x7F12378C (was game/AFxTorch.cpp): AFxTorch.

#include <new>
// The original's .rodata has these strings after "bad_alloc", and no code
// here uses them (TTextureFactory.h's two inline HAL-name functions and
// TRenderName.h's message).
#include "toshi/TTextureFactory.h"
#include "game/AFxTorch.h"
#include "game/AParticleManager.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ASoundManager.h"
#include "game/AEntityParams.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"


TDEFINE_CLASS(AFxTorch, ANTWorldEntity, 0x10000, 16);

AFxTorch::AFxTorch()
    : m_pFireEffect(TNULL)
    , m_pSmokeEffect(TNULL)
    , m_iStartOn(1)
    , m_iSound(-1)
{
}

AFxTorch::~AFxTorch()
{
    SetFireSound(0);
    AModelInstance *pModel = m_pModel.Get();
    if (pModel) {
        m_pModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }

}

void AFxTorch::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    a_pProperties->GetValue(m_strFireType, "FireType");
    a_pProperties->GetValue(m_strSmokeType, "SmokeType");

    TVector4 oVec(6.0f, 6.0f, 6.0f);
    a_pProperties->GetVector(oVec, "AABBDimensions");
    SetHalfSize(oVec);

    a_pProperties->GetIntAsBool(m_iStartOn, "StartOn");
    a_pProperties->GetValue(m_fSmokeOffset, "SmokeOffset");
    TFLOAT fGlowSize;
    TFLOAT fGlowOffset;
    a_pProperties->GetValue(fGlowSize, "GlowSize");
    a_pProperties->GetValue(fGlowOffset, "GlowOffset");

    TPString8 strGlowModel;
    a_pProperties->GetValue(strGlowModel, "GlowModel");
    AModelManager *pManager = AModelManager::ms_pSingleton;
    const TString8 *pName = strGlowModel;
    AModelInstance *pModel = pManager->CreateInstance(*pName);
    if (m_pModel.Get() != pModel)
        m_pModel = pModel;
    m_pModel->SetMatrix(TMatrix44::IDENTITY);
    m_pModel->SetVisible(0);
    m_pModel->SetBlendModeAlpha();
    m_pModel->m_iFlags |= 0x10;
    AModelInstance *pGlowModel = m_pModel;
    TFLOAT fGlowW = fGlowSize * 0.5f + fGlowOffset;
    TVector4 oGlowVec(0.0f, 0.0f, 0.0f, fGlowW);
    pGlowModel->SetBoundingSphere(oGlowVec);
    oGlowVec.Set(fGlowSize, fGlowOffset, fGlowSize, 1.0f);
    m_pModel->SetScale(oGlowVec);
    m_pModel->SetVisible(m_iStartOn);
}

void AFxTorch::SetMatrix(const TMatrix44 &a_rcTransform)
{
    m_pModel->SetPosition(a_rcTransform.GetTranslation());
    TMatrix44 oMatrix = a_rcTransform;
    oMatrix.GetTranslation().y += GetHalfSize()->y;
    ANTWorldEntity::SetMatrix(oMatrix);
}

void AFxTorch::SetPosition(const TVector4 &a_rcPosition)
{
    m_pModel->SetPosition(a_rcPosition);
    TVector4 oPosition = a_rcPosition;
    oPosition.y = oPosition.y + GetHalfSize()->y;
    ANTWorldEntity::SetPosition(oPosition);
}

void AFxTorch::StartEffects()
{
    TVector4 oPosition = m_vTranslation;
    oPosition.y -= GetHalfSize()->y;
    m_pFireEffect = AParticleManager::ms_pSingleton->StartEffect(m_strFireType, oPosition, TVector4::VEC_NEGY, 1);
    oPosition.y -= m_fSmokeOffset;
    m_pSmokeEffect = AParticleManager::ms_pSingleton->StartEffect(m_strSmokeType, oPosition, TVector4::VEC_NEGY, 1);
    SetFireSound(1);
}

void AFxTorch::StopEffects()
{
    if (m_pFireEffect) {
        ((AParticleSystemGeneric *)m_pFireEffect)->StopEmitting(0, 1);
        m_pFireEffect = TNULL;
    }
    if (m_pSmokeEffect) {
        ((AParticleSystemGeneric *)m_pSmokeEffect)->StopEmitting(0, 1);
        m_pSmokeEffect = TNULL;
    }
}

void AFxTorch::OnVisibilityChanged(TBOOL a_bOn)
{
    ANTWorldEntity::OnVisibilityChanged(a_bOn);
    if (m_iStartOn) {
        if (a_bOn) {
            StartEffects();
            return;
        }
        StopEffects();
    }
}

void AFxTorch::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
}

void AFxTorch::PreRenderUpdate()
{
    ANTWorldEntity::PreRenderUpdate();
    m_pModel->UpdateBillboard();
}

TINT AFxTorch::IsVisible()
{
    return m_pModel->m_iFlags & 1;
}

void AFxTorch::SetFireSound(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_iSound == -1)
            m_iSound = ASoundManager::ms_pSingleton->PlayCue3D(0xA4, *(const TVector3 *)&m_vTranslation, -1.0f);
    } else if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
    }
}

void AFxTorch::Tick(TFLOAT a_fDeltaTime)
{
    TFLOAT fDistSq = TVector4::DistanceSq(ACameraManager::ms_pSingleton->GetCurrentCamera()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), m_vTranslation);
    TINT iNear = fDistSq <= 400.0f;
    if (iNear == 0)
        SetFireSound(0);
    else
        SetFireSound(1);
    ANTWorldEntity::Tick(a_fDeltaTime);
}
