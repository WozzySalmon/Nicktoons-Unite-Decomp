// Unit 0x7F191D90-0x7F192F74 (was game/Unk7F191D90.cpp): AWeaponFreezeRay
// (include/game/AWeaponFreezeRay.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AWeaponFreezeRay.h"
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ANTWorldEntity.h"
#include "game/AGameplayData.h"
#include "game/AProjectileFreezeRayCharged.h"
#include "game/AProjectileFreezeRay.h"
#include "game/AProjectileManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPString8Static.h"
#include "toshi/TString8.h"

TDEFINE_CLASS(AWeaponFreezeRay, ATimmyWeapon, 0x10000, 4);

TPString8Static g_oAWeaponFreezeRayName = "timmyfreeze";

extern TPString8 g_strGloveSnowflake __asm__("g_strGloveSnowflake");

AWeaponFreezeRay::AWeaponFreezeRay()
    : m_pEffect20(TNULL), m_iVisible(0)
{
    m_pAnimatable = CreateModel(&g_oAWeaponFreezeRayName.m_oString);
    m_pAnimatable->GetModelRef()->Unk7F05D0AC();
    m_iNozzleBone = m_pAnimatable->GetModelRef()->GetBone(TString8("nozzle", 0));
    m_pSnowflake = g_pModelManager->CreateInstance(TString8("fx_snowflake", 0));
    m_pSnowflake->SetMatrix(TMatrix44::IDENTITY);
    m_pSnowflake->SetVisible(0);
    m_pSnowflake->SetBlendModeAlpha();
    m_pSnowflake->m_iFlags = (TUINT8)(m_pSnowflake->m_iFlags | 0x10);
    SetModelUnk20(m_pSnowflake, AGameplayData::ms_pSingleton->m_pEffects->m_fSnowflakeScale);
    m_pGlowModel = g_pModelManager->CreateInstance(TString8("fx_glowwhite", 0));
    m_pGlowModel->SetMatrix(TMatrix44::IDENTITY);
    m_pGlowModel->SetVisible(0);
    m_pGlowModel->SetBlendModeAlpha();
    m_pGlowModel->m_iFlags = (TUINT8)(m_pGlowModel->m_iFlags | 0x10);
    m_pGlowModel->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 1.0f));
    {
        AEffectTuning *pInner = AGameplayData::ms_pSingleton->m_pEffects;
        m_pGlowModel->m_vScale = TVector4(pInner->m_fFreezeGlowWidth, pInner->m_fFreezeGlowLength, pInner->m_fFreezeGlowWidth, 1.0f);
    }
}

AWeaponFreezeRay::~AWeaponFreezeRay()
{
    if (m_pGlowModel) {
        AModelInstance *pModel14 = m_pGlowModel.Get();
        m_pGlowModel = TNULL;
        g_pModelManager->DestroyInstance(pModel14);
    }
    if (m_pSnowflake) {
        AModelInstance *pModel10 = m_pSnowflake.Get();
        m_pSnowflake = TNULL;
        g_pModelManager->DestroyInstance(pModel10);
    }
    DestroyModel(m_pAnimatable);
    m_pAnimatable = TNULL;
}

void AWeaponFreezeRay::AttachTo(void *a_pUnk)
{
    {
        TRef<AModelInstance> oRef = m_pAnimatable->GetModelRef();
        ((AModelInstance *)oRef.Get())->SetCallback(&ANTWorldEntity::UpdateAttachmentsCallback, a_pUnk);
    }
    m_pEntity = a_pUnk;
}

void AWeaponFreezeRay::SetVisible(TBOOL a_bUnk)
{
    if (m_iVisible == a_bUnk)
        return;
    m_pSnowflake->SetVisible(a_bUnk);
    m_pGlowModel->SetVisible(a_bUnk);
    m_iVisible = a_bUnk;
    if (a_bUnk) {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iNozzleBone, oMatrix);
        m_pEffect20 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
            g_strGloveSnowflake, oMatrix.GetTranslation(), TVector4::VEC_POSY, 1);
    } else if (m_pEffect20) {
        m_pEffect20->StopEmitting(0, 1);
        m_pEffect20 = TNULL;
    }
}

void AWeaponFreezeRay::UpdateAttachments()
{
    TMatrix44 oMatrix;
    m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iNozzleBone, oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation();
    if (m_pEffect20)
        m_pEffect20->SetPosition(vPosition);
    m_pGlowModel->SetPosition(vPosition);
    m_pGlowModel->UpdateBillboard();
    TMatrix44 oModelMatrix;
    m_pGlowModel->GetMatrix(oModelMatrix);
    m_pSnowflake->SetPosition(vPosition - (oModelMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeGlowLength));
    m_pSnowflake->UpdateBillboard();
}

void AWeaponFreezeRay::Update(TFLOAT a_fDeltaTime)
{
    m_pSnowflake->AddTurn(AGameplayData::ms_pSingleton->m_pEffects->m_fSnowflakeTurnSpeed * a_fDeltaTime);
}

void AWeaponFreezeRay::SetChargeScale(TFLOAT a_fValue)
{
    AEffectTuning *pInner = AGameplayData::ms_pSingleton->m_pEffects;
    m_pGlowModel->m_vScale = TVector4(pInner->m_fFreezeGlowWidth, pInner->m_fFreezeGlowLength, pInner->m_fFreezeGlowWidth, 1.0f) * a_fValue;
    TFLOAT fValue = AGameplayData::ms_pSingleton->m_pEffects->m_fSnowflakeScale * a_fValue;
    m_pSnowflake->m_vScale.Set(fValue, fValue, fValue, 1.0f);
    m_pAnimatable->GetModelRef()->m_vScale.Set(a_fValue, a_fValue, a_fValue, 1.0f);
}

void AWeaponFreezeRay::Fire(const TVector4 &a_rVec, TBOOL a_bUnk)
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iNozzleBone, oMatrix);
    vPosition = oMatrix.GetTranslation();
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(GetEntity());
    // The motor is also the part whose slot 11 gives the damage value.
    TUnk7F193680Part *pPart = (TUnk7F193680Part *)pEntity->m_oComponents.m_pMotor;
    TFLOAT fDamage = pPart->Unk5C();

    if (a_bUnk) {
        TVector4 vDirection = a_rVec;
        vDirection.NormaliseXZ();
        TMatrix44 oDirectionMatrix;
        oDirectionMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);
        oDirectionMatrix.RotateX2(AGameplayData::ms_pSingleton->m_pEffects->m_fFreezePitch * 0.017453294f);
        oDirectionMatrix.GetBasisVector4(BASISVECTOR_FORWARD, vDirection);
        TVector4 vFireDirection = vDirection * (fDamage * 0.5f);
        TVector4 vExtra = vDirection * AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeSpeed;
        vFireDirection.Add(vExtra);
        vFireDirection.w = 1.0f;
        AProjectileShotView *pProjectile = AProjectileManager::ms_pSingleton->Fire(0x11, vPosition, vFireDirection);
        if (pProjectile) {
            // Type 0x11 is the charged freeze-ray projectile.
            ((AProjectileFreezeRayCharged *)pProjectile)->StartCharging(static_cast<TUnk7F183518 *>(m_pEntity));
            Rumble(1, 2, 4);
        }
    }
    else {
        TVector4 vDirection = a_rVec * (fDamage * 0.5f + AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeChargedSpeed);
        vDirection.w = 1.0f;
        AProjectileShotView *pProjectile = AProjectileManager::ms_pSingleton->Fire(0x10, vPosition, vDirection);
        if (pProjectile)
            // Type 0x10 is the freeze-ray projectile.
            ((AProjectileFreezeRay *)pProjectile)->SetUp(static_cast<TUnk7F1820F8Obj *>(m_pEntity), 0);
    }
    GetShotCost(a_bUnk, 1);
}

TVector4 AWeaponFreezeRay::GetMuzzlePosition()
{
    TMatrix44 oMatrix;
    m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iNozzleBone, oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation();
    return vPosition;
}

inline TINT AWeaponFreezeRay::GetWeaponType() { return 0xF; }
inline void *AWeaponFreezeRay::GetWeaponModel() { return m_pAnimatable; }
inline TBOOL AWeaponFreezeRay::IsVisible() { return (TBOOL)m_iVisible; }
