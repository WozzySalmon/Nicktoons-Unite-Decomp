// Unit 0x7F17A2F4-0x7F17AE9C (was game/AProjectileCleft.cpp): AProjectileCleft
// (include/game/AProjectileCleft.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileCleft.h"
#include "game/AParticleManager.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "game/ARandom.h"
#include "game/ACollisionManager2.h"
#include "game/AGameplayData.h"
#include "game/ACrystalPool.h"
#include "toshi/TRandom.h"

extern TPString8 g_strCleftguyFragments;
extern TINT g_uiProjectileHitMask;

TDEFINE_CLASS(AProjectileCleft, AProjectile, 0x10000, 16);


AProjectileCleft::AProjectileCleft()
    : AProjectile(0x16)
    , m_pShooter(TNULL)
    , m_pEffect(TNULL)
{
}

AProjectileCleft::~AProjectileCleft()
{
    if (m_pEffect != TNULL) {
        m_pEffect->m_pData->m_iEndTrail = 1;
        m_pEffect = TNULL;
    }
}

extern const TFLOAT g_fCleftGroundCos;

void AProjectileCleft::Update(TFLOAT a_fDeltaTime)
{
    m_fTimeLeft -= a_fDeltaTime;
    if (m_fTimeLeft <= 0.0f) {
        Finish();
        return;
    }

    TVector4 vStart = m_vPosition;
    AProjectile::Update(a_fDeltaTime);
    TVector4 vDelta = m_vPosition;
    vDelta -= vStart;
    TFLOAT fMag = vDelta.Magnitude();
    vDelta.Multiply(1.0f / fMag);

    ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(
        vStart, vDelta, fMag, m_pShooter->m_pCollision, TNULL, 0x20, 0xC1, g_uiProjectileHitMask);
    if (pHit != TNULL) {
        if (pHit->m_iOwnerKind - 1 <= 1U) {
            TVector4 vHit = vStart + vDelta * fMag;
            GetHitEntity(pHit)->HandleMessage(
                m_pShooter != TNULL ? static_cast<TObject *>(m_pShooter) : TNULL, 0x15, &vHit);
        }
        Finish();
        return;
    }

    TVector4 vHit;
    TVector4 vNormal;
    TFLOAT fRange = AGameplayData::ms_pSingleton->m_pEffects->m_fCleftHitDistance;
    TBOOL bHit = TFALSE;
    if (ACollisionManager2::ms_pSingleton->CollideRayUp(fRange, m_pShooter->m_pCollision, &vStart, &vHit, &vNormal))
        bHit = g_fCleftGroundCos <= vNormal.DotProduct3(TVector4::VEC_NEGY);

    if (bHit == TTRUE) {
        if (m_pEffect != TNULL) {
            m_pEffect->m_pData->m_pSystem->SetPosition(vHit);
            m_fEmitRemainder = m_pEffect->m_pData->m_pType->m_afEmitRate[0] * a_fDeltaTime + m_fEmitRemainder;
            TINT iCount = (TINT)m_fEmitRemainder;
            if (iCount > 0) {
                for (TINT i = 0; i < iCount; i++) {
                    AParticle *pParticle = m_pEffect->EmitOne();
                    if (pParticle != TNULL) {
                        pParticle->SetMatrix(m_aMatrices[m_iNextMatrix]);
                        if (++m_iNextMatrix > 0x13)
                            m_iNextMatrix = 0;
                    }
                }
                m_fEmitRemainder -= (TFLOAT)iCount;
            }
            m_pEffect->FaceCamera();
        }

        TVector4 vDirection = m_vVelocity;
        vDirection.Normalise();
        vDirection.Negate3();
        vDirection.Multiply(0.2f);

        if (m_iHasFireCrack == 1) {
            TVector4 vOffset = (vHit + vDirection) - m_vLastFireCrack;
            TFLOAT fDistance = vOffset.NormaliseMag();
            if (fDistance > 0.8f * 0.8f) {
                do {
                    m_vLastFireCrack.Add(vOffset * 0.8f * 0.8f);
                    fDistance -= 0.8f * 0.8f;
                    ACrystalPool::ms_pSingleton->SpawnFireCrack(m_vLastFireCrack, vNormal, vDelta);
                } while (fDistance > 0.8f * 0.8f);
            }
        } else {
            TVector4 vTarget = vHit + vDirection;
            m_vLastFireCrack = vTarget;
            ACrystalPool::ms_pSingleton->SpawnFireCrack(m_vLastFireCrack, vNormal, vDelta);
            m_iHasFireCrack = 1;
        }
    }

    m_fTrailTime -= a_fDeltaTime;
    if (m_fTrailTime > 0.0f)
        return;

    m_fTrailTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(AGameplayData::ms_pSingleton->m_pEffects->m_fCleftCrackMin, AGameplayData::ms_pSingleton->m_pEffects->m_fCleftCrackMax);

    if (bHit == TTRUE) {
        vDelta.Negate3(vDelta);
        ACrystalPool::ms_pSingleton->SpawnFire(vHit, vNormal, vDelta);
    } else {
        Finish();
    }
}

void AProjectileCleft::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();
    m_iHasFireCrack = 0;
    m_vLastFireCrack = a_rcPosition;
    m_fTrailTime = 0.0f;

    AParticleSystemGeneric *pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strCleftguyFragments, a_rcPosition, TVector4::VEC_NEGY, TTRUE);
    if (pEffect != TNULL) {
        m_pEffect = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strCleftguyFragments);
        m_fEmitRemainder = 0.0f;
        m_iNextMatrix = 0;
        for (TINT i = 0; i <= 0x13; i++)
            m_aMatrices[i] = TMatrix44::IDENTITY;
    }
}

void AProjectileCleft::SetUp(TFLOAT a_fTimeLeft, void *a_pShooter)
{
    m_pShooter = (ANTWorldEntity *)a_pShooter;
    m_fTimeLeft = a_fTimeLeft;
}

void AProjectileCleft::Finish()
{
    if (m_iActive == 0)
        return;

    AProjectile::Finish();
    m_pShooter = TNULL;
    if (m_pEffect != TNULL) {
        m_pEffect->m_pData->m_iEndTrail = 1;
        m_pEffect = TNULL;
    }
}

void AProjectileCleft::OnLifeTimeEnd()
{
    Finish();
}

TFLOAT AProjectileCleft::UnkStripped() { return -1.0f; }
