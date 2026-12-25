// Unit 0x7F1820F8-0x7F183040 (was game/Unk7F1820F8.cpp): AProjectileFreezeRay
// (include/game/AProjectileFreezeRay.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's constants and vtables.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileFreezeRay.h"
#include "game/AParticle.h"
#include "game/AWeaponGhostFist.h"

// Untouched units' functions and globals used by the projectile and by its
// collision-query callback; all of them keep their addresses' names.
extern TINT g_uiProjectileHitMask;
extern TPString8 g_strAirPuffFreezeHit;
extern TPString8 g_strFreezeDecal;
extern const TFLOAT g_fFreezeGroundCos;

TDEFINE_CLASS(AProjectileFreezeRay, AProjectile, 0x10000, 16);

AProjectileFreezeRay::AProjectileFreezeRay()
    : AProjectile(0x10), m_pShooter(TNULL), m_pTrail(0), m_iTrailToggle(0)
{
    m_iNextMatrix = 0;
    m_iHitFreezable = 0;
}

AProjectileFreezeRay::~AProjectileFreezeRay() {}

void AProjectileFreezeRay::Update(TFLOAT a_fDeltaTime)
{
    m_fTraceTime -= a_fDeltaTime;
    if (m_fTraceTime <= 0.0f) {
        Finish();
        return;
    }

    TVector4 vOldPosition(m_vPosition);
    AProjectile::Update(a_fDeltaTime);
    if (!m_iHit) {
        TVector4 vDirection(m_vPosition);
        vDirection -= vOldPosition;
        TFLOAT fDistance = vDirection.Magnitude();
        vDirection.Multiply(1.0f / fDistance);

        AFreezeRayFunctor oQuery;
        oQuery.m_pOwner = this;
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vOldPosition, vDirection, fDistance,
                                 m_pShooter->m_pCollision, &oQuery, 0x20, 0xC1, g_uiProjectileHitMask);
        if (pHit != TNULL || m_iHitFreezable) {
            if (pHit != TNULL && (TUINT)(pHit->m_iOwnerKind - 1) <= 1U) {
                TObject &rObject = *pHit->m_pOwner;
                ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
                if (rEntity.CanBeFrozen())
                    AIceCubeManager::ms_pSingleton->FreezeEntity(GetHitEntity(pHit));
            }
            AParticleManager::ms_pSingleton->StartEffect(g_strAirPuffFreezeHit, m_vPosition, TVector4::VEC_NEGY, TTRUE);
            Finish();
            m_iHitFreezable = 0;
            return;
        }
    }

    m_fTrailTime -= a_fDeltaTime;
    if (m_fTrailTime <= 0.0f) {
        m_fTrailTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(
            AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeTrailMinTime, AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeTrailMaxTime);
        TVector4 vHitPosition;
        TVector4 vNormal;
        TVector4 vSpread(m_vSide);
        vSpread *= ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(
            -AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeTrailSpread, AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeTrailSpread);
        TVector4 vTarget = vOldPosition + vSpread;
        if (FindGround(vTarget, vHitPosition, vNormal) == 1) {
            ACrystalPool::ms_pSingleton->SpawnIce(vHitPosition, vNormal);
            if (m_iTrailToggle && m_pTrail) {
                AParticle *pParticle = m_pTrail->EmitOne();
                if (pParticle != TNULL) {
                    vHitPosition.y += -0.02f;
                    pParticle->SetPositionRef(vHitPosition);
                    m_aTrailMatrices[m_iNextMatrix].LookAtDirection(vNormal, TVector4::VEC_POSX);
                    TFLOAT fTwoPi = g_fTwoPi;
                    m_aTrailMatrices[m_iNextMatrix].RotateZ2(fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat());
                    pParticle->SetMatrix(m_aTrailMatrices[m_iNextMatrix]);
                    ++m_iNextMatrix;
                }
            }
        } else {
            Finish();
        }
        m_iTrailToggle ^= 1;
    }
}

void AProjectileFreezeRay::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vPosition = a_rUnk10;
    m_vVelocity = a_rUnk20;
    m_iActive = 1;
    ResetLifeTime();

    AEffectTuning *pCfg = AGameplayData::ms_pSingleton->m_pEffects;
    TFLOAT fMin = pCfg->m_fFreezeTrailMinTime;
    TFLOAT fMax = pCfg->m_fFreezeTrailMaxTime;
    m_fTrailTime = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();

    TVector4 vDirection(a_rUnk20);
    vDirection.Normalise();
    m_vSide.CrossProduct(vDirection, TVector4::VEC_NEGY);

    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strFreezeDecal, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (pEffect != TNULL) {
        m_pTrail = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strFreezeDecal);
    }
    m_iTrailToggle = 0;
    m_iNextMatrix = 0;
}

void AProjectileFreezeRay::SetUp(ANTWorldEntity *a_pShooter, TBOOL a_bUnk474)
{
    m_pShooter = a_pShooter;
    m_iHit = a_bUnk474;
    if (a_bUnk474) {
        m_fTraceTime = AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeTraceTime;
    } else {
        m_fTraceTime = AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeTraceTime2;
    }
}

void AProjectileFreezeRay::Finish()
{
    if (m_iActive == 0)
        return;

    AProjectile::Finish();
    m_pShooter = TNULL;
    AParticleEmitter *pEffect = m_pTrail;
    if (pEffect != TNULL) {
        pEffect->m_pData->m_pSystem->StopEmitting(0, 1);
        m_pTrail = TNULL;
    }
}

void AProjectileFreezeRay::OnLifeTimeEnd()
{
    Finish();
}

TBOOL AProjectileFreezeRay::FindGround(const TVector4 &a_rUnk10, TVector4 &a_rOut, TVector4 &a_rNormal)
{
    {
        TFLOAT fDistance = AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeTraceDistance;
        ACollisionHitList oHits;
        AFreezeRayFunctor oQuery;
        oQuery.m_pOwner = this;
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
                                 a_rUnk10, TVector4::VEC_POSY, fDistance, &oHits,
                                 m_pShooter->m_pCollision, &oQuery, 0xA, -0xB1, 0x27);
        if (pHit != TNULL && (TUINT)(pHit->m_iOwnerKind - 1) <= 1U && fDistance >= 0.0f &&
            GetHitEntity(pHit)->TestEntityBits(0x80)) {
            a_rOut = a_rUnk10 + TVector4::VEC_POSY * fDistance;
            a_rNormal = TVector4::VEC_NEGY;
            return 1;
        }
    }
    {
        TFLOAT fDistance = AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeTraceDistance;
        ACollisionHitList oHits;
        AFreezeRayFunctor oQuery;
        oQuery.m_pOwner = this;
        if (ACollisionManager2::ms_pSingleton->CollideRay(a_rUnk10, TVector4::VEC_POSY, fDistance,
                        &oHits, m_pShooter->m_pCollision, &oQuery, 1, -0xB1, 0x27) != 0) {
            ACollisionHitList *pHits = &oHits;
            ACollisionHitListIterator oCur = pHits->Begin();
            if (oCur != pHits->End()) {
                a_rOut = a_rUnk10 + TVector4::VEC_POSY * fDistance;
                a_rNormal = GetHitNormal(&oCur.m_pHits->m_aHits[oCur.m_iIndex]);
                if (g_fFreezeGroundCos <= a_rNormal.DotProduct3(TVector4::VEC_NEGY))
                    return 1;
            }
        }
    }
    return 0;
}

// The original's .rodata has one more -1.0f after FindGround's constants:
// the constant of a function the linker removed.
static TSTRIPPED TFLOAT AProjectileFreezeRay_StrippedNegOne() { return -1.0f; }

inline TBOOL AFreezeRayFunctor::HitNonSolidObject(ACollisionObject *a_pHit)
{
    if ((TUINT)(a_pHit->m_iOwnerKind - 1) <= 1U) {
        TObject &rObject = *a_pHit->m_pOwner;
        TClass *pClass = &APropTrigger::ms_oClass;
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        if (rObject.GetClass()->IsA(pClass)) {
            // A fresh read of the hit object after the class test; the
            // casts go through named references, so there is no null test.
            TObject &rTriggerObject = *a_pHit->m_pOwner;
            ANTWorldEntity &rTrigger = static_cast<ANTWorldEntity &>(rTriggerObject);
            rTrigger.OnTouched(*static_cast<TObject *>(m_pOwner), TNULL, TNULL, TNULL);
        } else if (rEntity.CanBeFrozen()) {
            AIceCubeManager::ms_pSingleton->FreezeEntity(&rEntity);
            m_pOwner->m_iHitFreezable = 1;
        }
    }
    return TFALSE;
}
