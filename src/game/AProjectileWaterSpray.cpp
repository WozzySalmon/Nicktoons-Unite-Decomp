// Unit 0x7F18A464-0x7F18ADD0 (was game/AProjectileWaterSpray.cpp): AProjectileWaterSpray
// (include/game/AProjectileWaterSpray.h).

#include <new>
// The original's .rodata has TTextureFactory's strings between "bad_alloc"
// and this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TSingleton.h"
#include "game/AProjectileWaterSpray.h"
#include "game/AProjectileCollisionFunctor.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "game/AWaterSplashManager.h"
#include "game/AParticleManager.h"
#include "toshi/TMath.h"

extern TPString8 g_strExplosionWater;
extern TINT g_uiProjectileHitMask;

TDEFINE_CLASS(AProjectileWaterSpray, AProjectile, 0x10000, 16);

AProjectileWaterSpray::AProjectileWaterSpray()
    : AProjectile(2)
{
    m_pSource = TNULL;
    m_pParticle = TNULL;
}

AProjectileWaterSpray::~AProjectileWaterSpray() {}

void AProjectileWaterSpray::Update(TFLOAT a_fDeltaTime)
{
    m_vVelocity.y += a_fDeltaTime * 3.92f;
    TVector4 vStart = m_vPosition;
    TVector4 vDir = m_vVelocity;
    vDir.Normalise();
    AProjectile::Update(a_fDeltaTime);

    m_pParticle->m_vPosition = m_vPosition;
    TVector4 vNormal = m_vVelocity;
    vNormal.Normalise();
    vNormal.w = 1.0f;
    TVector4 vDirection = vNormal;
    vDirection.Add(m_vOwnerVelocity);
    vDirection.Normalise();
    AParticle *pParticle = m_pParticle;
    for (TINT i = 0; i < 4; i++)
        (&pParticle->m_fUnk6C)[i] = vDirection.AsArray()[i];

    TFLOAT fDistance = TVector4::Distance(vStart, m_vPosition);
    AProjectileCollisionFunctor oCallback;
    oCallback.m_pProjectile = this;
    ACollisionHitList oHits;

    ACollisionManager2 *pManager = ACollisionManager2::GetSingleton();
    ACollisionObject *pIgnore = TNULL;
    if (m_pSource != TNULL)
        pIgnore = m_pSource->m_pCollision;

    ACollisionObject *pResult = pManager->CollideRay(
        vStart, vDir, fDistance, &oHits, pIgnore, &oCallback, TNULL, 0x41, g_uiProjectileHitMask);
    if (pResult != TNULL) {
        TVector4 vHit = vStart + vDir * fDistance;
        if (m_iUnk64 != 0) {
            TBOOL bFound = TFALSE;
            ACollisionHitListIterator it(0, (ACollisionHitList *)TNULL);
            it = oHits.Begin();
            for (; it != oHits.End(); ++it) {
                ACollisionHitRecord *pHit = &it.m_pHits->m_aHits[it.m_iIndex];
                if (pHit->m_iEntity == 0) {
                    TVector4 vSurface = GetHitNormal(pHit);
                    if (TMath::Abs(vSurface.DotProduct3(TVector4::VEC_NEGY)) >= 0.75f) {
                        AWaterSplashManager::ms_pSingleton->StartSplash(vHit, vSurface, 0, 0.5f);
                        bFound = TTRUE;
                        break;
                    }
                }
            }
            if (!bFound) {
                TVector4 vBack = vDir;
                vBack.Set(-vBack.x, -vBack.y, -vBack.z, vBack.w);
                AParticleManager::ms_pSingleton->StartEffect(g_strExplosionWater, vHit, vBack, TTRUE);
            }
        }

        if ((TUINT)(pResult->m_iOwnerKind - 1) <= 1) {
            TObject &rObject = *pResult->m_pOwner;
            ANTWorldEntity &rTarget = static_cast<ANTWorldEntity &>(rObject);
            rTarget.HandleMessage(static_cast<TObject *>(this), 0x22, &vHit);
        }
        Finish();
        // The jump this return makes is where the loop pass moves the
        // found-a-surface block to (the original has it at the end).
        return;
    }
}

void AProjectileWaterSpray::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();
}

void AProjectileWaterSpray::Finish()
{
    if (m_iActive == 0)
        return;

    AProjectile::Finish();
    m_pParticle->Reset();
    m_pParticle = TNULL;
    m_pSource = TNULL;
}

void AProjectileWaterSpray::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileWaterSpray::SetUp(AParticle *a_pParticle, void *a_pEntity,
                                       TINT a_iType, TINT a_iUnk64, const TVector4 &a_rVec, TFLOAT a_fUnk44)
{
    m_pSource = (ANTWorldEntity *)a_pEntity;
    m_fUnk44 = a_fUnk44;
    m_pParticle = a_pParticle;
    m_vOwnerVelocity = a_rVec;
    m_iUnk64 = a_iUnk64;
    a_pParticle->m_vPosition = m_vPosition;
}


inline TBOOL AProjectileCollisionFunctor::HitNonSolidObject(ACollisionObject *a_pHit)
{
    if (a_pHit->m_pOwner->IsA(&APropTrigger::ms_oClass)) {
        TObject &rObject = *a_pHit->m_pOwner;
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        rEntity.OnTouched(*static_cast<TObject *>(m_pProjectile), TNULL, TNULL, TNULL);
    } else if (a_pHit->m_pOwner->IsA(&APropWater::ms_oClass)) {
        TObject &rObject = *a_pHit->m_pOwner;
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        rEntity.OnTouched(*static_cast<TObject *>(m_pProjectile), TNULL, TNULL, TNULL);
    }
    return TFALSE;
}

// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT AProjectileWaterSpray_StrippedMinusOne() { return -1.0f; }
