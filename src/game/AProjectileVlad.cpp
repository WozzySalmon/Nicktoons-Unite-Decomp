// Unit 0x7F172DD0-0x7F174AB4 (was game/AProjectileVlad.cpp): AProjectileVlad
// (include/game/AProjectileVlad.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/ACalamitous.h"
#include "game/AEnemy.h"
#include "game/AModelInstance.h"
#include "game/ANTCharEntity.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/AActor.h"
#include "game/AProjectileVlad.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/AModelManager.h"
#include "game/ACollisionHitView.h"
#include "game/ACollisionManager2.h"
#include "game/AEntityHash.h"
#include "game/ABossData.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

// Pooled names, filled in by a TPString8Initialiser table.
extern TPString8 g_strAnimLoop;
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");
extern TPString8 g_strFxVladchargemissile;
extern TPString8 g_strVladMissileExplosionSparks;
extern TPString8 g_strVladMissileImpact;
extern TPString8 g_strVladMissileTrail;

// The model manager.
extern AModelManager *g_pModelManager __asm__("g_pModelManager");
extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS(AProjectileVlad, AProjectile, 0x10000, 16);

AProjectileVlad::AProjectileVlad()
    : AProjectile(0x13)
    , m_pChargeAnimation(TNULL)
    , m_pActor(TNULL)
    , m_iStage(0)
    , m_pChargeAnimatable(TNULL)
    , m_pSpawnEffect(TNULL)
    , m_oShadow(this, 0xFFD3FCFF, 3.0f)
{
    m_fChargeTime = 0.0f;
    m_apModels1[0] = TNULL;
    m_apModels1[1] = TNULL;
    m_apModels2[0] = TNULL;
    m_apModels2[1] = TNULL;
}

AProjectileVlad::~AProjectileVlad()
{
    Finish();
}

// The object a hit found, as a character (callers test IsA(AEnemy) first).
// Casting a reference parameter leaves out the pointer cast's null test.
static inline ANTCharEntity &AsCharEntity(TObject &a_rObject)
{
    return static_cast<ANTCharEntity &>(a_rObject);
}

void AProjectileVlad::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    m_fChargeTime += a_fDeltaTime;

    switch (m_iStage) {
    case 0:
        break;
    case 1: {
        TFLOAT fScale = 0.5f;
        if (m_fChargeTime < 0.5f)
            fScale += m_fChargeTime * 2.0f * 0.5f;
        else
            fScale = 1.0f;

        TVector4 vStart(m_vPosition);
        TVector4 vDirection(m_vVelocity);
        vDirection.Normalise();
        AProjectile::Update(a_fDeltaTime);

        if (m_pChargeAnimatable) {
            m_pChargeAnimatable->GetModelRef()->SetPosition(m_vPosition);
            SetModelUnk20(m_pChargeAnimatable->GetModelRef(), fScale);
        }

        TFLOAT fTwoPi = g_fTwoPi;
        TFLOAT fSin, fCos;
        TMath::SinCos(m_fChargeTime * fTwoPi * 0.333f, fSin, fCos);
        TFLOAT fSpread = m_fChargeTime * 0.2f * fTwoPi;
        if (m_apModels1[0]) {
            m_apModels1[0]->SetPosition(m_vPosition);
            m_apModels1[0]->SetOpacity(fSin * 0.5f + 0.5f);
            m_apModels1[0]->m_fTurn = fSpread;
            SetModelUnk20(m_apModels1[0], fScale);
        }
        if (m_apModels1[1]) {
            m_apModels1[1]->SetPosition(m_vPosition);
            m_apModels1[1]->SetOpacity(fCos * 0.5f + 0.5f);
            m_apModels1[1]->m_fTurn = -fSpread;
            SetModelUnk20(m_apModels1[1], fScale);
        }
        if (m_pSpawnEffect) {
            m_pSpawnEffect->SetPosition(vStart);
            m_pSpawnEffect->SetDirection(vDirection);
        }
        m_oShadow.UpdateBelowOwner();

        TFLOAT fDistance = TVector4::Distance(vStart, m_vPosition);
        ACollisionHitList oHits;
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
            vStart, vDirection, fDistance, &oHits, TNULL, TNULL, 0, -0x294, 0x27);
        if (pHit != TNULL) {
            if ((!pHit->m_pOwner->IsA(&AEnemy::ms_oClass) ||
                 (pHit->m_pOwner->IsA(&AEnemy::ms_oClass) &&
                  AsCharEntity(*pHit->m_pOwner).m_iPossessed != 0)) &&
                !pHit->m_pOwner->IsA(&ACalamitous::ms_oClass)) {
                StartImpactEffects(vStart + vDirection * fDistance);
                m_iStage = 2;
                return;
            }
        }

        TUINT32 uiFound;
        AEntityHashResult *aResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vPosition, 0.05f, &uiFound,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiFound; ++i) {
            if (aResults[i].m_pEntity == m_pActor)
                continue;
            if (!aResults[i].m_pEntity->IsCharacter())
                continue;
            ANTWorldEntity *pEntity = aResults[i].m_pEntity;
            if (!pEntity->IsA(&AEnemy::ms_oClass) ||
                (pEntity->IsA(&AEnemy::ms_oClass) &&
                 static_cast<ANTCharEntity *>(pEntity)->m_iPossessed != 0 &&
                 !pEntity->IsA(&ACalamitous::ms_oClass))) {
                StartImpactEffects(vStart + vDirection * fDistance);
                m_iStage = 2;
            }
        }
        break;
    }
    case 2:
        if (m_afSpreadTimes[0] <= 0.0f && m_afSpreadTimes[1] <= 0.0f) {
            Finish();
            return;
        }
        UpdateImpactRing(a_fDeltaTime, 0);
        if (m_fChargeTime >= 0.25f)
            UpdateImpactRing(a_fDeltaTime, 1);
        break;
    }
}

void AProjectileVlad::StartImpactEffects(const TVector4 &a_rPosition)
{
    TVector4 vPosition(a_rPosition);
    AParticleManager::ms_pSingleton->StartEffect(g_strVladMissileExplosionSparks, vPosition, TVector4::VEC_NEGY, TTRUE);
    AParticleManager::ms_pSingleton->StartEffect(g_strVladMissileImpact, vPosition, TVector4::VEC_NEGY, TTRUE);

    vPosition += TVector4::VEC_NEGY * 0.02f;
    m_apModels2[0]->SetPosition(vPosition);
    m_apModels2[1]->SetPosition(vPosition);
    m_apModels2[0]->SetVisible(1);
    m_apModels2[1]->SetVisible(1);
    m_fChargeTime = 0.0f;
    if (m_pChargeAnimatable)
        m_pChargeAnimatable->SetVisible(0);

    for (TINT i = 0; i < 2; ++i) {
        if (m_apModels1[i])
            m_apModels1[i]->SetVisible(0);
    }

    if (m_pSpawnEffect) {
        m_pSpawnEffect->StopEmitting(0, 1);
        m_pSpawnEffect = TNULL;
    }

    TUINT32 uiCount;
    AEntityHashResult *aResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vPosition, g_pBossData->m_pEffects->m_fVladShotRadius,
            &uiCount, TNULL, 0, 0x1F4, 0);
    for (TUINT32 i = 0; i < uiCount; ++i) {
        if (!aResults[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass))
            continue;

        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(aResults[i].m_pEntity);
        if (pChar->IsA(&AEnemy::ms_oClass) && pChar->m_iPossessed != 0 && pChar->GetPhasedOut() == TNULL)
            pChar->HandleMessage(static_cast<TObject *>(this), 0x50, &m_vPosition);
        else if (pChar->IsA(&APlayerEntity::ms_oClass) && pChar->GetPhasedOut() == TNULL &&
                 static_cast<APlayerEntity *>(pChar)->m_pPossessedCharacter == TNULL)
            pChar->HandleMessage(static_cast<TObject *>(this), 0x50, &m_vPosition);
    }
}

void AProjectileVlad::UpdateBillboards()
{
    if (m_pChargeAnimatable) {
        TRef<AModelInstance> oModel(m_pChargeAnimatable->GetModelRef());
        oModel->UpdateBillboard();
    }
    for (TINT i = 0; i < 2; ++i) {
        AModelInstance *pModel = m_apModels1[i];
        if (pModel)
            pModel->UpdateBillboard();
    }
}

void AProjectileVlad::Finish()
{
    if (m_pChargeAnimatable) {
        {
            TRef<ANamedAnimationSet> oSet(m_pChargeAnimatable->m_oAnimations.m_pNamedAnimationSet);
            oSet->RemoveAnimation(m_pChargeAnimation);
        }
        delete m_pChargeAnimation;
        m_pChargeAnimation = TNULL;
        m_pChargeAnimatable->SetVisible(0);
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pChargeAnimatable);
        m_pChargeAnimatable = TNULL;
    }
    for (TINT i = 0; i < 2; ++i) {
        if (m_apModels1[i]) {
            AModelInstance *pModel = m_apModels1[i].Get();
            m_apModels1[i] = TNULL;
            g_pModelManager->DestroyInstance(pModel);
        }
    }
    for (TINT i = 0; i < 2; ++i) {
        if (m_apModels2[i]) {
            AModelInstance *pModel = m_apModels2[i].Get();
            m_apModels2[i] = TNULL;
            g_pModelManager->DestroyInstance(pModel);
        }
    }
    if (m_pSpawnEffect) {
        m_pSpawnEffect->StopEmitting(0, 1);
        m_pSpawnEffect = TNULL;
    }
    AProjectile::Finish();
    m_oShadow.Stop();
    m_iStage = 0;
}

void AProjectileVlad::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileVlad::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vPosition = a_rUnk10;
    m_vVelocity = a_rUnk20;
    m_iActive = 1;
    ResetLifeTime();

    TVector4 vDirection(a_rUnk20);
    vDirection.Normalise();
    m_vPosition = a_rUnk10;

    m_pSpawnEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strVladMissileTrail, m_vPosition, vDirection, TTRUE);

    AAnimatableObjectManagerView *pManager = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pManager->FindType(&g_strFxVladchargemissile);
    if (pFound == TNULL)
        m_pChargeAnimatable = (AAnimatableObject *)pManager->CreateObjectFromModel("fx_vladchargemissile", 0, 0);
    else
        m_pChargeAnimatable = (AAnimatableObject *)pManager->CreateObjectFromType(pFound, 0, 0);

    if (m_pChargeAnimatable) {
        CreateAnimations();
        m_pChargeAnimatable->PlayAnimation(g_strAnimLoop);
        {
            TRef<AModelInstance> oModel(m_pChargeAnimatable->GetModelRef());
            oModel->SetFXBlendMode2();
        }
        {
            TRef<AModelInstance> oModel(m_pChargeAnimatable->GetModelRef());
            oModel->m_iFlags |= 0x10;
        }
        {
            TRef<AModelInstance> oModel(m_pChargeAnimatable->GetModelRef());
            oModel->SetFXMaterialFlag(1);
        }
        {
            TRef<AModelInstance> oModel(m_pChargeAnimatable->GetModelRef());
            oModel->SetPosition(a_rUnk10);
        }
        {
            TRef<AModelInstance> oModel(m_pChargeAnimatable->GetModelRef());
            oModel->m_vScale.Set(0.5f, 0.5f, 0.5f, 1.0f);
        }
        m_pChargeAnimatable->SetVisible(1);
    }

    for (TINT i = 0; i < 2; ++i) {
        if (!m_apModels1[i]) {
            m_apModels1[i] = g_pModelManager->CreateInstance(TString8("fx_vladchargemissileadd"));
            m_apModels1[i]->SetBlendModeByClass();
            m_apModels1[i]->m_iFlags |= 0x10;
            m_apModels1[i]->SetVisible(1);
            m_apModels1[i]->SetPosition(a_rUnk10);
            m_apModels1[i]->m_vScale.Set(0.5f, 0.5f, 0.5f, 1.0f);
        }
    }
    for (TINT i = 0; i < 2; ++i) {
        if (!m_apModels2[i]) {
            m_apModels2[i] = g_pModelManager->CreateInstance(TString8("fx_spawnring"));
            m_apModels2[i]->SetVisible(0);
            m_apModels2[i]->SetBlendModeAlpha();
            m_apModels2[i]->SetMatrix(TMatrix44::IDENTITY);
            m_apModels2[i]->SetOpacity(0.0f);
            m_afSpreadTimes[i] = 1.5f;
            m_afRingScales[i] = 0.0f;
        }
    }
    m_fChargeTime = 0.0f;
    m_oShadow.Start();
    m_iStage = 1;
}

void AProjectileVlad::UpdateImpactRing(TFLOAT a_fDeltaTime, TINT a_iIndex)
{
    m_afRingScales[a_iIndex] = a_fDeltaTime * 1.5f + m_afRingScales[a_iIndex];
    TFLOAT fValue = m_afRingScales[a_iIndex];
    SetModelUnk20(m_apModels2[a_iIndex], fValue);
    m_afSpreadTimes[a_iIndex] -= a_fDeltaTime;
    if (m_afSpreadTimes[a_iIndex] < 0.0f)
        m_afSpreadTimes[a_iIndex] = 0.0f;
    TFLOAT fScaled = m_afSpreadTimes[a_iIndex] * 0.6666667f;
    if (fScaled > 0.66f)
        m_apModels2[a_iIndex]->SetOpacity(1.0f);
    else
        m_apModels2[a_iIndex]->SetOpacity(fScaled * 1.5151515f);
}

void AProjectileVlad::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pChargeAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pChargeAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pChargeAnimation->Create(&g_strAnimLoop, m_pChargeAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pChargeAnimation);
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT AProjectileVlad_StrippedMinusOne() { return -1.0f; }
