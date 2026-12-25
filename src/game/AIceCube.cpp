// Unit 0x7F1FBFF8-0x7F1FD52C: AIceCube.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AIceCube.h"
#include "game/ANTCharEntity.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACrystalFire.h"
#include "game/ACrystalFireCrack.h"
#include "game/ACrystalIce.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/AModelManager.h"
#include "game/AGameplayData.h"
#include "game/AEntityHash.h"
#include "game/ANTEntityManager.h"
#include "game/AProjectileManager.h"
#include "game/ACrystalPool.h"
#include "game/AProjectileDebris.h"
#include "game/ARandomHelpers.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

extern TPString8 g_strCleftDecal __asm__("g_strCleftDecal");
extern TPString8 g_strFxIcecube __asm__("g_strFxIcecube");
extern TPString8 g_strIceShredsFreeze __asm__("g_strIceShredsFreeze");
extern AModelManager *g_pModelManager __asm__("g_pModelManager");

TINT IsPlayerAttack(TINT a_iUnk) __asm__("IsPlayerAttack__Fi");
TINT IsPropAttack(TINT a_iUnk) __asm__("IsPropAttack__Fi");

// Its static initialiser is named after this, the file's first global.
template <> ACrystalPool *TSingleton<ACrystalPool>::ms_pSingleton = TNULL;

TDEFINE_CLASS(AIceCube, ANTWorldEntityStaticMesh, 0x10000, 16);

AIceCube::AIceCube()
    : ANTWorldEntityStaticMesh(g_strFxIcecube), m_oCubeGrow(0.0f), m_oCubeFade(1.0f), m_oPoolGrow(0.0f), m_oPoolFade(1.0f),
      m_pFrozen(TNULL), m_vCubeSize(1.0f, 1.0f, 1.0f, 1.0f), m_iPhase(-1), m_fFrozenTime(0.0f)
{
    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), 0);

    m_oCubeGrow.AddKey(4.0f, 1.0f);
    m_oCubeGrow.AddKey(-2.5f, 0.8f);
    m_oCubeGrow.AddKey(2.5f, 1.0f);
    m_oCubeFade.AddKey(-0.01f, 0.98f);
    m_oCubeFade.AddKey(-0.2f, 0.0f);
    m_oPoolGrow.AddKey(0.2f, 0.4f);
    m_oPoolGrow.AddKey(0.05f, 1.0f);
    m_oPoolFade.AddKey(-0.2f, 0.0f);

    // The block ends the vector before the name temporary below, which
    // takes the same stack slot in the original.
    {
        m_oStaticMesh.GetModel()->SetBlendModeAlpha();
        m_oStaticMesh.GetModel()->SetFXMaterialFlag(1);
        TVector4 oVec(0.0f, 0.0f, 0.5f, 1.0f);
        m_oStaticMesh.GetModel()->SetBoundingSphere(oVec);
        oVec.Set(1.0f, 1.0f, 1.0f, 1.0f);
        SetHalfSize(oVec);
    }
    SetMatrix(TMatrix44::IDENTITY);
    SetVisible(0);

    m_pWaterPool = g_pModelManager->CreateInstance(TString8("fx_waterpool"));
    m_pWaterPool->SetVisible(0);
    m_pWaterPool->m_vScale.Set(0.1f, 0.1f, 0.1f, 1.0f);
    m_pWaterPool->SetBlendModeAlpha();
}

AIceCube::~AIceCube()
{
    delete m_pCollision;
    if (m_pWaterPool) {
        AModelInstance *pModel = m_pWaterPool;
        m_pWaterPool = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
}

void AIceCube::SetHalfSize(const TVector4 &a_rcColour)
{
    ANTWorldEntityStaticMesh::SetHalfSize(a_rcColour);
    m_pCollision->m_vHalfSize = a_rcColour;
    TVector4 oVec = GetCentre();
    m_pCollision->m_vCentre = oVec;
    UpdateRadius();
}

void AIceCube::Freeze(ANTWorldEntity *a_pEntity)
{
    m_pFrozen = a_pEntity;
    m_iPhase = 0;

    TVector4 oPosition(a_pEntity->m_vTranslation);
    a_pEntity->HandleMessage(static_cast<TObject *>(this), 0x11, &oPosition);
    SetMatrix(a_pEntity->GetTransform());

    if (a_pEntity->IsHostile())
        m_pCollision->m_iFlags = 0x80;
    else
        m_pCollision->m_iFlags = -1;

    a_pEntity->GetIceCubeSize(m_vCubeSize);
    TVector4 oColour = m_vCubeSize * 0.001f;
    m_oStaticMesh.m_vScale = oColour;
    oColour.Set(m_vCubeSize.x, m_vCubeSize.z, m_vCubeSize.y, 1.0f);
    oColour.Multiply(0.5f);
    SetHalfSize(oColour);
    m_vFullScale = oColour;

    HitNearbyEntities();
    SetVisible(1);
    SetInHash(TTRUE);
    m_oCubeGrow.Reset();
    m_oCubeFade.Reset();
    m_oPoolGrow.Reset();
    m_oPoolFade.Reset();

    m_pWaterPool->SetMatrix(m_pFrozen->GetTransform());
    m_pWaterPool->m_vScale.Set(0.1f, 0.1f, 0.1f, 1.0f);
    m_pWaterPool->SetOpacity(1.0f);
    if (m_pFrozen->ShowsIceCube())
        m_pWaterPool->SetVisible(1);
    else
        m_pWaterPool->SetVisible(0);

    AParticleManager::ms_pSingleton->StartEffect(g_strIceShredsFreeze, a_pEntity->GetCentre(), TVector4::VEC_NEGY, TTRUE);
}

void AIceCube::Shatter()
{
    HitNearbyEntities();
    m_oCubeGrow.Reset();
    m_oCubeFade.Reset();
    m_oPoolGrow.Reset();
    m_oPoolFade.Reset();
    AParticleManager *pParticles = AParticleManager::ms_pSingleton;
    TVector4 oPosition = m_pFrozen->GetCentre();
    pParticles->StartEffect(g_strIceShredsFreeze, oPosition, TVector4::VEC_NEGY, TTRUE);
}

void AIceCube::HitNearbyEntities()
{
    if (m_pFrozen->IsHostile())
        return;

    TFLOAT fRadius = (m_pFrozen->GetHalfSize()->x > m_pFrozen->GetHalfSize()->z)
                        ? m_pFrozen->GetHalfSize()->x
                        : m_pFrozen->GetHalfSize()->z;
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount,
                                                                         TNULL, 0, 0x1F4, 0);

    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            ANTWorldEntity *pEntity = apFound[i].m_pEntity;
            if (pEntity->IsPlayer() || pEntity->IsHostile()) {
                TVector4 oPosition(pEntity->m_vTranslation);
                if (oPosition.y > -m_vFullScale.y)
                    oPosition.y -= m_vFullScale.y;
                pEntity->SetPosition(oPosition);
            }
        }
    }
}

void AIceCube::Tick(TFLOAT a_fDeltaTime)
{
    if (!IsInUse())
        return;

    switch (m_iPhase) {
    case -1:
        break;
    case 0: {
        AKeyframedValue *pUnk = &m_oCubeGrow;
        pUnk->Update(a_fDeltaTime);
        TFLOAT fGrow = pUnk->m_fValue;
        TMath::Clip(fGrow, 0.001f, 1.0f);
        m_oStaticMesh.m_vScale = m_vCubeSize * fGrow;
        m_oStaticMesh.m_fOpacity = 1.0f;
        if (fGrow >= 1.0f && pUnk->m_iCurrent > 1) {
            m_iPhase = 1;
            m_fFrozenTime = AGameplayData::ms_pSingleton->m_pEffects->m_fIceCubeTime;
        }
        break;
    }
    case 1: {
        m_fFrozenTime -= a_fDeltaTime;
        if (m_fFrozenTime <= 0.0f) {
            AKeyframedValue *pUnk = &m_oCubeGrow;
            pUnk->m_fStart = 1.0f;
            pUnk->ClearKeys();
            pUnk->AddKey(0.1f, 1.0f);
            pUnk->AddKey(-0.05f, 0.7f);
            pUnk->AddKey(-0.07f, 0.5f);
            pUnk->AddKey(-0.11f, 0.1f);
            m_iPhase = 2;
        }
        break;
    }
    case 2: {
        AKeyframedValue *pUnk100 = &m_oCubeGrow;
        AKeyframedValue *pUnk188 = &m_oPoolGrow;
        pUnk100->Update(a_fDeltaTime);
        TFLOAT fGrow = pUnk100->m_fValue;
        TMath::Clip(fGrow, 0.001f, 1.0f);
        // The original computes this scaled colour and never reads it.
        TVector4 oScaled = m_vCubeSize * fGrow;
        TVector4 oColour(m_vCubeSize.x, m_vCubeSize.y, m_vCubeSize.z * fGrow, 1.0f);
        m_oStaticMesh.m_vScale = oColour;
        oColour.Set(m_vFullScale.x, m_vFullScale.y * fGrow, m_vFullScale.z, 1.0f);
        SetHalfSize(oColour);

        pUnk188->Update(a_fDeltaTime);
        TFLOAT fFade = pUnk188->m_fValue;
        TMath::Clip(fFade, 0.001f, 1.0f);
        m_pWaterPool->SetScale(m_vCubeSize * fFade);
        if (fGrow < 0.7f) {
            AKeyframedValue *pUnk144 = &m_oCubeFade;
            pUnk144->Update(a_fDeltaTime);
            m_oStaticMesh.m_fOpacity = pUnk144->m_fValue;
        }
        if (fGrow < 0.3f) {
            AKeyframedValue *pUnk1CC = &m_oPoolFade;
            pUnk1CC->Update(a_fDeltaTime);
            TFLOAT fAlpha = pUnk1CC->m_fValue;
            m_pWaterPool->SetOpacity(fAlpha);
            if (m_pFrozen)
                ReleaseEntity();
            if (fAlpha <= 0.0f) {
                Reset();
                return;
            }
        }
        break;
    }
    }

    ANTWorldEntity::Tick(a_fDeltaTime);
}

void AIceCube::ReleaseEntity()
{
    if (m_pFrozen) {
        m_pFrozen->OnFrozen(0);
        SetInHash(TFALSE);
        m_pFrozen = TNULL;
        m_pCollision->m_iFlags = 0;
    }
}

void AIceCube::Reset()
{
    AKeyframedValue *pUnk = &m_oCubeGrow;
    ReleaseEntity();
    SetVisible(0);
    m_iPhase = -1;
    pUnk->m_fStart = 0.0f;
    pUnk->ClearKeys();
    pUnk->AddKey(4.0f, 1.0f);
    pUnk->AddKey(-2.5f, 0.8f);
    pUnk->AddKey(2.5f, 1.0f);
    m_pWaterPool->SetVisible(0);
}

void AIceCube::Explode()
{
    SpawnShards();
    m_pFrozen->OnIceCubeBroken();
    ASoundManager::ms_pSingleton->PlayCue3D(0x54, m_vTranslation.AsVector3(), -1.0f);
    Reset();
}

void AIceCube::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    ANTWorldEntity::OnTouched(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
}

void AIceCube::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    TBOOL bActive = m_iPhase != -1;
    if (bActive) {
        if (a_iUnk == 0x11) {
            Shatter();
            return;
        }
        if (IsPlayerAttack(a_iUnk) || IsPropAttack(a_iUnk))
            Explode();
    }
}

void AIceCube::SpawnShards()
{
    TVector4 oPosition = GetCentre();
    TVector4 oVelocity = TVector4::VEC_ZERO;
    TVector4 oBaseScale(3.0f, 3.0f, 3.0f, 1.0f);
    TVector4 oScale = oBaseScale;

    for (TINT i = 0; i < 10; i++) {
        oVelocity = GetRandomThrowVelocity(2, GetHalfSize()->x + 7.0f, GetHalfSize()->y + 10.0f, 4);
        TFLOAT fScale = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.01f, 1.0f);
        oScale.Multiply(fScale);

        AProjectileShotView *pProjectile = AProjectileManager::ms_pSingleton->Fire(7, oPosition, oVelocity);
        if (pProjectile) {
            TVector4 oProjectileScale = oScale;
            TVector4 oZero = TVector4::VEC_ZERO;
            // AProjectileManager::Fire made an AProjectileDebris (type 7).
            ((AProjectileDebris *)pProjectile)->SetModel(TString8("fx_iceshred"), oProjectileScale, oZero);
            pProjectile->m_pShooter = this;
        }
        oScale = oBaseScale;
    }
}

inline TFLOAT AIceCube::GetEyeHeight()
{
    return GetHalfSize()->y * 0.5f;
}

inline TBOOL AIceCube::IsAttackableProp()
{
    return TTRUE;
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT AIceCube_StrippedMinusOne() { return -1.0f; }
