// Unit 0x7F1856EC-0x7F185EE4 (was game/AProjectileGhostWail.cpp): AProjectileGhostWail
// (include/game/AProjectileGhostWail.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's float constants and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileGhostWail.h"
#include "game/ANTWorldEntity.h"
#include "game/AModelManager.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

TDEFINE_CLASS(AProjectileGhostWail, AProjectile, 0x10000, 16);

AProjectileGhostWail::AProjectileGhostWail()
    : AProjectile(0xE), m_pShooter(TNULL), m_oOpacity(0.0f)
{
    m_iKind = 0;
    AModelManager *pManager = AModelManager::ms_pSingleton;
    {
        TString8 oName("fx_ghostwail", 0);
        m_pModel = pManager->CreateInstance(oName);
    }
    m_pModel->SetMatrix(TMatrix44::IDENTITY);
    m_pModel->SetVisible(0);
    m_pModel->SetBlendModeByClass();
    m_pModel->SetFXMaterialFlag(0);
}

AProjectileGhostWail::~AProjectileGhostWail()
{
    if (m_pModel) {
        AModelInstance *pModel = m_pModel.Get();
        m_pModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void AProjectileGhostWail::Update(TFLOAT a_fDeltaTime)
{
    AKeyframedValue *pUnk = &m_oOpacity;
    pUnk->Update(a_fDeltaTime);
    TFLOAT fValue = pUnk->m_fValue;
    TMath::Clip(fValue, 0.0f, 1.0f);
    if (fValue <= 0.0f) {
        Finish();
        return;
    }

    m_pModel->SetOpacity(fValue);
    AProjectile::Update(a_fDeltaTime);
    m_pModel->SetPosition(m_vPosition);

    m_fScale += m_fScaleSpeed * a_fDeltaTime;
    TMath::Clip(m_fScale, 0.15f, 2.0f);
    m_pModel->m_vScale.Set(m_fScale, m_fScale, m_fScale, 1.0f);
    m_fScaleSpeed += m_fScaleSpeed * -m_fScaleDrag * a_fDeltaTime;

    TVector4 oQuery(m_vPosition);
    oQuery.w = m_fScale * 0.5f;
    TVector4 oUnk;
    TFLOAT fDist = 0.0f;
    ACollisionObject *pFound = ACollisionManager2::ms_pSingleton->CollideSphere(
        &oQuery, &fDist, &oUnk, m_pShooter->m_pCollision, TNULL, 0x22, 0xC1, 0x27);
    if (pFound) {
        TObject &rObject = *pFound->m_pOwner;
        ANTWorldEntity &rTarget = static_cast<ANTWorldEntity &>(rObject);
        switch (m_iKind) {
        case 0:
            rTarget.HandleMessage(static_cast<TObject *>(this), 0x1A, &m_vPosition);
            break;
        case 1:
            rTarget.HandleMessage(static_cast<TObject *>(this), 0x1B, &m_vPosition);
            break;
        case 2:
            rTarget.HandleMessage(static_cast<TObject *>(this), 0x1C, &m_vPosition);
            break;
        }
    }
}

void AProjectileGhostWail::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();

    m_pModel->SetOpacity(0.0f);
    m_pModel->SetVisible(1);
    m_oOpacity.Reset();
    m_fScale = 0.15f;
}

void AProjectileGhostWail::SetUp(TFLOAT a_fUnused, ANTWorldEntity *a_pShooter, TFLOAT a_f94,
                                       TMatrix44 &a_rMatrix, TFLOAT a_f90, TFLOAT a_fUnk1,
                                       TFLOAT a_fTime1, TFLOAT a_fUnk2, TFLOAT a_fTime2,
                                       TFLOAT a_f98, TINT a_iKind)
{
    m_pShooter = a_pShooter;
    m_pModel->SetMatrix(a_rMatrix);
    m_fScaleDrag = a_f94;
    m_fScaleSpeed = a_f90;
    m_oOpacity.ClearKeys();
    m_oOpacity.AddKey(a_fUnk1, a_fTime1);
    m_oOpacity.AddKey(a_fUnk2, a_fTime2);
    m_fUnk98 = a_f98;
    m_iKind = a_iKind;
}

void AProjectileGhostWail::Finish()
{
    if (m_iActive != 0) {
        AProjectile::Finish();
        m_pModel->SetVisible(0);
        m_pShooter = TNULL;
    }
}

void AProjectileGhostWail::OnLifeTimeEnd()
{
    Finish();
}

// Stand-in for a removed inline member: its -1.0f stays in this unit's
// .rodata after the other constants.
TSTRIPPED TFLOAT AProjectileGhostWail::UnkStripped() { return -1.0f; }
