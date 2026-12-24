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

extern TPString8 lbl_80197068 __asm__("lbl_80197068");

AWeaponFreezeRay::AWeaponFreezeRay()
    : m_pEffect20(TNULL), m_iUnk24(0)
{
    m_pUnk18 = CreateModel(&g_oAWeaponFreezeRayName.m_oString);
    m_pUnk18->GetModelRef()->Unk7F05D0AC();
    m_iUnk1C = m_pUnk18->GetModelRef()->GetBone(TString8("nozzle", 0));
    m_oUnk10 = lbl_801958A0->CreateInstance(TString8("fx_snowflake", 0));
    m_oUnk10->SetMatrix(TMatrix44::IDENTITY);
    m_oUnk10->SetVisible(0);
    m_oUnk10->SetBlendModeAlpha();
    m_oUnk10->m_uiUnk14 = (TUINT8)(m_oUnk10->m_uiUnk14 | 0x10);
    SetModelUnk20(m_oUnk10, AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk88);
    m_oUnk14 = lbl_801958A0->CreateInstance(TString8("fx_glowwhite", 0));
    m_oUnk14->SetMatrix(TMatrix44::IDENTITY);
    m_oUnk14->SetVisible(0);
    m_oUnk14->SetBlendModeAlpha();
    m_oUnk14->m_uiUnk14 = (TUINT8)(m_oUnk14->m_uiUnk14 | 0x10);
    m_oUnk14->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 1.0f));
    {
        APlayerData *pInner = AGameplayData::ms_pSingleton->m_pUnk34;
        m_oUnk14->m_vUnk20 = TVector4(pInner->m_fUnk8C, pInner->m_fUnk90, pInner->m_fUnk8C, 1.0f);
    }
}

AWeaponFreezeRay::~AWeaponFreezeRay()
{
    if (m_oUnk14) {
        AModelInstance *pModel14 = m_oUnk14.Get();
        m_oUnk14 = TNULL;
        lbl_801958A0->DestroyInstance(pModel14);
    }
    if (m_oUnk10) {
        AModelInstance *pModel10 = m_oUnk10.Get();
        m_oUnk10 = TNULL;
        lbl_801958A0->DestroyInstance(pModel10);
    }
    DestroyModel(m_pUnk18);
    m_pUnk18 = TNULL;
}

void AWeaponFreezeRay::AttachTo(void *a_pUnk)
{
    {
        TRef<AModelInstance> oRef = m_pUnk18->GetModelRef();
        ((AModelInstance *)oRef.Get())->SetCallback(&ANTWorldEntity::UpdateAttachmentsCallback, a_pUnk);
    }
    m_pEntity = a_pUnk;
}

void AWeaponFreezeRay::SetVisible(TBOOL a_bUnk)
{
    if (m_iUnk24 == a_bUnk)
        return;
    m_oUnk10->SetVisible(a_bUnk);
    m_oUnk14->SetVisible(a_bUnk);
    m_iUnk24 = a_bUnk;
    if (a_bUnk) {
        TMatrix44 oMatrix;
        m_pUnk18->GetModelRef()->GetBoneMatrix(m_iUnk1C, oMatrix);
        m_pEffect20 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
            lbl_80197068, oMatrix.GetTranslation(), TVector4::VEC_POSY, 1);
    } else if (m_pEffect20) {
        m_pEffect20->StopEmitting(0, 1);
        m_pEffect20 = TNULL;
    }
}

void AWeaponFreezeRay::UpdateAttachments()
{
    TMatrix44 oMatrix;
    m_pUnk18->GetModelRef()->GetBoneMatrix(m_iUnk1C, oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation();
    if (m_pEffect20)
        m_pEffect20->SetPosition(vPosition);
    m_oUnk14->SetPosition(vPosition);
    m_oUnk14->UpdateBillboard();
    TMatrix44 oModelMatrix;
    m_oUnk14->GetMatrix(oModelMatrix);
    m_oUnk10->SetPosition(vPosition - (oModelMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk90));
    m_oUnk10->UpdateBillboard();
}

void AWeaponFreezeRay::Update(TFLOAT a_fDeltaTime)
{
    m_oUnk10->AddTurn(AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk84 * a_fDeltaTime);
}

void AWeaponFreezeRay::SetChargeScale(TFLOAT a_fValue)
{
    APlayerData *pInner = AGameplayData::ms_pSingleton->m_pUnk34;
    m_oUnk14->m_vUnk20 = TVector4(pInner->m_fUnk8C, pInner->m_fUnk90, pInner->m_fUnk8C, 1.0f) * a_fValue;
    TFLOAT fValue = AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk88 * a_fValue;
    m_oUnk10->m_vUnk20.Set(fValue, fValue, fValue, 1.0f);
    m_pUnk18->GetModelRef()->m_vUnk20.Set(a_fValue, a_fValue, a_fValue, 1.0f);
}

void AWeaponFreezeRay::Fire(const TVector4 &a_rVec, TBOOL a_bUnk)
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    m_pUnk18->GetModelRef()->GetBoneMatrix(m_iUnk1C, oMatrix);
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
        oDirectionMatrix.RotateX2(AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk80 * 0.017453294f);
        oDirectionMatrix.GetBasisVector4(BASISVECTOR_FORWARD, vDirection);
        TVector4 vFireDirection = vDirection * (fDamage * 0.5f);
        TVector4 vExtra = vDirection * AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk7C;
        vFireDirection.Add(vExtra);
        vFireDirection.w = 1.0f;
        TUnk7F16D7CC *pProjectile = AProjectileManager::ms_pSingleton->Fire(0x11, vPosition, vFireDirection);
        if (pProjectile) {
            // Type 0x11 is the charged freeze-ray projectile.
            ((AProjectileFreezeRayCharged *)pProjectile)->StartCharging(static_cast<TUnk7F183518 *>(m_pEntity));
            Rumble(1, 2, 4);
        }
    }
    else {
        TVector4 vDirection = a_rVec * (fDamage * 0.5f + AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk78);
        vDirection.w = 1.0f;
        TUnk7F16D7CC *pProjectile = AProjectileManager::ms_pSingleton->Fire(0x10, vPosition, vDirection);
        if (pProjectile)
            // Type 0x10 is the freeze-ray projectile.
            ((AProjectileFreezeRay *)pProjectile)->SetUp(static_cast<TUnk7F1820F8Obj *>(m_pEntity), 0);
    }
    GetShotCost(a_bUnk, 1);
}

TVector4 AWeaponFreezeRay::GetMuzzlePosition()
{
    TMatrix44 oMatrix;
    m_pUnk18->GetModelRef()->GetBoneMatrix(m_iUnk1C, oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation();
    return vPosition;
}

inline TINT AWeaponFreezeRay::GetWeaponType() { return 0xF; }
inline void *AWeaponFreezeRay::GetWeaponModel() { return m_pUnk18; }
inline TBOOL AWeaponFreezeRay::IsVisible() { return (TBOOL)m_iUnk24; }
