// Unit 0x7F1896A4-0x7F18A464 (was game/AProjectileWaterCannon.cpp): AProjectileWaterCannon.

#include <new>
#include "toshi/TTextureFactory.h"
// Nothing here uses them, but the original's .rodata has these strings after
// "bad_alloc", before this unit's floats and vtable.
#include "game/AProjectileWaterCannon.h"
#include "game/AParticleManager.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ACalamitous.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/APlayerEntity.h"
#include "game/ACollisionManager2.h"
#include "game/AEntityHash.h"
#include "game/ABossData.h"
#include "toshi/TPString8.h"
#include "toshi/TMatrix44.h"


TDEFINE_CLASS(AProjectileWaterCannon, AProjectile, 0x10000, 16);

AProjectileWaterCannon::AProjectileWaterCannon()
    : AProjectile(0x15), m_iUnk40(0), m_pEffect(TNULL), m_pModel(TNULL), m_fSplashOpacity(0.0f),
      m_fTimeLeft(0.0f), m_iStage(0)
{
}

AProjectileWaterCannon::~AProjectileWaterCannon()
{
    if (m_pModel) {
        if (m_pModel) {
            AModelInstance *pModel = m_pModel.Get();
            m_pModel = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
}

void AProjectileWaterCannon::OnLifeTimeEnd()
{
    HitPlayersNearby(m_vPosition);
    m_pModel->SetVisible(0);
    Finish();
}

void AProjectileWaterCannon::Update(TFLOAT a_fDeltaTime)
{
    switch (m_iStage) {
    case 0:
        break;
    case 1: {
        TVector4 vStart(m_vPosition);
        TVector4 vDirection(m_vVelocity);
        vDirection.Normalise();
        AProjectile::Update(a_fDeltaTime);

        if (m_pEffect) {
            m_pEffect->m_vPosition = vStart;
            m_pEffect->SetDirection(vDirection);
        }

        TFLOAT fDistance = TVector4::Distance(vStart, m_vPosition);
        ACollisionHitList oHits;
        ACollisionObject *pResult = ACollisionManager2::ms_pSingleton->CollideRay(
            vStart, vDirection, fDistance, &oHits, 0, 0, 0, 0x16C, 0x27);
        if (pResult) {
            if (!pResult->m_pOwner->IsA(&AJellyFishHarvester::ms_oClass)) {
                if (!pResult->m_pOwner->IsA(&ACalamitous::ms_oClass)) {
                    TVector4 vHit = vStart + vDirection * fDistance;
                    m_vVelocity.Set(0.0f, 0.0f, 0.0f, 1.0f);
                    HitPlayersNearby(vHit);
                }
            }
        }
        break;
    }
    case 2:
        UpdateSplash(a_fDeltaTime);
        break;
    }
}

void AProjectileWaterCannon::HitPlayersNearby(const TVector4 &a_rPosition)
{
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vPosition, ABossData::ms_pSingleton->m_pTuning->m_fWaterCannonRadius,
            &uiCount, TNULL, 0, 0x1F4, 0);

    for (TUINT32 i = 0; i < uiCount; ++i) {
        if (apFound[i].m_pEntity->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
            APlayerEntity *pPlayer = static_cast<APlayerEntity *>(apFound[i].m_pEntity);
            if (pPlayer->IsDead() == 0)
                pPlayer->HandleMessage(static_cast<TObject *>(this), 0x53, const_cast<TVector4 *>(&a_rPosition));
        }
    }

    if (m_pEffect) {
        m_pEffect->StopEmitting(0, 1);
        m_pEffect = TNULL;
    }

    AParticleManager::ms_pSingleton->StartEffect(g_strHarvesterCannonExplosion, m_vPosition, TVector4::VEC_NEGY, TTRUE);

    TVector4 vHit;
    TVector4 vNormal;
    TFLOAT fDistance = 3.0f;
    ACollisionManager2 *pCollision = ACollisionManager2::ms_pSingleton;
    TVector4 vPosition = m_vPosition + TVector4::VEC_NEGY;
    if (pCollision->CollideRayUp(fDistance, TNULL, &vPosition, &vHit, &vNormal) == 1) {
        if (__builtin_fabsf(vNormal.DotProduct3(TVector4::VEC_POSZ)) < 0.9f) {
            vNormal.Negate3(vNormal);
            TMatrix44 mtx = TMatrix44::IDENTITY;
            mtx.LookAtDirection(vNormal, TVector4::VEC_POSZ);
            TVector4 vUp = mtx.AsBasisVector4(BASISVECTOR_UP);
            mtx.AsBasisVector4(BASISVECTOR_UP) = mtx.AsBasisVector4(BASISVECTOR_FORWARD);
            vUp.Negate3(vUp);
            mtx.SetBasisVector4(BASISVECTOR_FORWARD, vUp);
            vHit.y += -0.02f;
            mtx.SetTranslation(vHit);

            m_pModel->SetMatrix(mtx);
            m_pModel->SetOpacity(0.0f);
            m_pModel->SetVisible(1);
            m_fSplashOpacity = 1.0f - fDistance * 0.33333334f;
        }
        else {
            m_pModel->SetVisible(0);
        }
    }
    else {
        m_pModel->SetVisible(0);
    }
    m_iStage = 2;
    m_fTimeLeft = 0.0f;
}

void AProjectileWaterCannon::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    TVector4 vDirection(a_rcVelocity);
    vDirection.Normalise();
    m_pEffect = static_cast<AParticleSystemGeneric *>(
        AParticleManager::ms_pSingleton->StartEffect(g_strHarvesterWaterCannon, m_vPosition, vDirection, TTRUE));

    AModelInstance *pModel;
    AModelManager *pManager = AModelManager::ms_pSingleton;
    {
        TString8 oName("fx_bubblebombwave", 0);
        pModel = pManager->CreateInstance(oName);
        m_pModel = pModel;
    }
    m_pModel->SetMatrix(TMatrix44::IDENTITY);
    m_pModel->SetVisible(0);
    m_pModel->SetBlendModeAlpha();
    m_iStage = 1;
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();
}

void AProjectileWaterCannon::Finish()
{
    if (m_iActive == 0)
        return;

    if (m_pEffect) {
        m_pEffect->StopEmitting(0, 1);
        m_pEffect = TNULL;
    }
    if (m_pModel) {
        AModelInstance *pModel = m_pModel.Get();
        m_pModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    AProjectile::Finish();
    m_iStage = 0;
    m_iUnk40 = 0;
}

void AProjectileWaterCannon::UpdateSplash(TFLOAT a_fDeltaTime)
{
    TFLOAT fMin = -0.5f;
    TFLOAT fMid = -0.15f;
    TFLOAT fTimeLeft = m_fTimeLeft - a_fDeltaTime;
    m_fTimeLeft = fTimeLeft;
    if (fTimeLeft > fMin) {
        TFLOAT fValue = fTimeLeft - fMin;
        if (fTimeLeft < fMid)
            m_pModel->SetOpacity((fValue / (fMid - fMin)) * m_fSplashOpacity);
        else
            m_pModel->SetOpacity(1.0f);

        TFLOAT fScale = (1.0f - fValue / -fMin) * 2.9f + 0.1f;
        TVector4 vScale;
        vScale.Set(fScale, fScale, fScale, 1.0f);
        m_pModel->m_vScale = vScale;
    }
    else {
        m_pModel->SetVisible(0);
        Finish();
    }
}

// Stand-in for a stripped function: its -1.0f sits after UpdateSplash's
// constants, before the vtable.
static TSTRIPPED void AProjectileWaterCannon_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
