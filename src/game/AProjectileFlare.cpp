// Unit 0x7F17F9E4-0x7F180A14: AProjectileFlare
// (include/game/AProjectileFlare.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtables.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/ANickToonsWorldState.h"
#include "game/ASoundManager.h"
#include "game/ACollisionManager2.h"
#include "game/AEntityHash.h"
#include "game/APropIgnitableBreakable.h"
#include "game/APropInteractable.h"
#include "game/ANTWorldEntity.h"
#include "game/AEnemy.h"
#include "game/AProjectileManager.h"
#include "game/AProjectileFlare.h"
#include "game/AFlareCollisionFunctor.h"

extern TPString8 g_strFlare;
extern TPString8 g_strFlareSmoke;
extern TPString8 g_strFlareTrail;
extern TINT g_uiProjectileHitMask;
extern const TFLOAT g_fTwoPi;

TDEFINE_CLASS(AProjectileFlare, AProjectile, 0x10000, 16);

AProjectileFlare::AProjectileFlare()
    : AProjectile(0xB), m_pShooter(TNULL), m_pFlame(TNULL), m_pFlameEffect(TNULL), m_pEffect1(TNULL), m_pEffect2(TNULL),
      m_fSpiralAngle(0.0f), m_oRings(), m_iFlareState(0), m_iCharged(0), m_oShadow(this, 0xFFD3FCFF, 3.0f), m_iLevel(0),
      m_iHasTarget(0)
{
    m_vTargetPosition = TVector4::VEC_ZERO;
}

AProjectileFlare::~AProjectileFlare() {}

void AProjectileFlare::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    TINT iActive = 1;
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = iActive;
    ResetLifeTime();

    m_iFlareState = iActive;
    m_vFlamePosition = a_rcPosition;
    m_vDirection = a_rcVelocity;
    m_fBoostTime = 0.5f;

    m_pFlameEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strFlare, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pFlameEffect) {
        m_pFlame = (AParticle *)((AParticleSystemGeneric *)m_pFlameEffect)->GetEmitter(g_strFlare)->EmitOne();
        if (m_pFlame) {
            m_pFlame->m_vPosition = a_rcPosition;
            m_pFlame->m_fSize = 1.5625f;
        }
    }

    TVector4 vDirection(a_rcVelocity);
    vDirection.Normalise();
    m_pEffect1 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strFlareTrail, m_vPosition, vDirection, TTRUE);
    m_pEffect2 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strFlareSmoke, m_vPosition, TVector4::VEC_NEGY, TTRUE);
    m_oShadow.Start();
}

void AProjectileFlare::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    if (m_iFlareState == 1) {
        m_fBoostTime -= a_fDeltaTime;
        if (m_fBoostTime >= 0.0f) {
            TVector4 vDirection(m_vVelocity);
            vDirection.Normalise();
            vDirection.w = 1.0f;
            vDirection.Multiply(a_fDeltaTime * 25.0f);
            m_vVelocity += vDirection;
        }
        m_vVelocity.y += a_fDeltaTime * 9.8f;

        TVector4 vStart(m_vFlamePosition);
        AProjectile::Update(a_fDeltaTime);

        m_fSpiralAngle = 2.0f * m_vVelocity.Magnitude() * a_fDeltaTime + m_fSpiralAngle;
        if (g_fTwoPi <= m_fSpiralAngle)
            m_fSpiralAngle -= g_fTwoPi;

        TVector4 vRot;
        TMath::SinCos(m_fSpiralAngle, vRot.x, vRot.z);
        TVector4 vDirection(m_vVelocity);
        vRot.y = 0.0f;
        vRot.w = 1.0f;
        vDirection.Normalise();
        vDirection.w = 1.0f;
        TMatrix44 oMatrix;
        oMatrix.GetTranslation() = TVector4::VEC_ZERO;
        const TVector4 &rNegY = TVector4::VEC_NEGY;
        if (TMath::Abs(vDirection.DotProduct3(rNegY)) > 0.9f)
            oMatrix.LookAtDirection(vDirection, TVector4::VEC_POSZ);
        else
            oMatrix.LookAtDirection(vDirection, rNegY);
        oMatrix.TransformVector(vRot);
        m_vFlamePosition = m_vPosition + vRot * 0.2f;

        if (m_pFlame) {
            m_pFlame->m_vPosition = m_vFlamePosition;
        }
        if (m_pEffect1) {
            m_pEffect1->m_vPosition = m_vFlamePosition;
            m_pEffect1->SetDirection(vDirection);
        }
        if (m_pEffect2) {
            m_pEffect2->m_vPosition = m_vFlamePosition;
        }

        m_oShadow.UpdateBelowOwner();
        if (m_vVelocity.y >= 1.0f || (m_iHasTarget != 0 &&
            TVector4::DistanceSqXZ(m_vTargetPosition, m_vPosition) <= 1.0f)) {
            SpawnFallingFlares();
            return;
        }

        vDirection = m_vFlamePosition;
        vDirection -= vStart;
        TFLOAT fDistance = vDirection.Magnitude();
        vDirection.Multiply(1.0f / fDistance);

        AFlareCollisionFunctor oCallback;
        oCallback.m_pOwner = this;
        ACollisionHitList oHits;
        if (ACollisionManager2::ms_pSingleton->CollideRay(
                vStart, vDirection, fDistance, &oHits, m_pShooter->m_pCollision,
                &oCallback, 0x20, 0xC1, g_uiProjectileHitMask) != 0) {
            SpawnFallingFlares();
        }
        return;
    }

    m_oRings.Update(a_fDeltaTime);
    if (m_oRings.IsActive() == 0) {
        SpawnExplosion();
        Finish();
        return;
    }
    m_oShadow.UpdateBelowOwner();
}

void AProjectileFlare::SpawnFallingFlares()
{
    if (m_iLevel == 2 && m_iCharged != 0) {
        TVector4 aDirs[3];
        aDirs[0] = m_vDirection;
        aDirs[1] = m_vDirection;
        aDirs[2] = m_vDirection;
        aDirs[1].RotateY(g_fHalfPi * 0.5f);
        aDirs[2].RotateY(g_fHalfPi * -0.5f);
        for (TINT i = 0; i < 3; i++) {
            AProjectileFlare *pProjectile = (AProjectileFlare *)AProjectileManager::ms_pSingleton->Fire(0xB, m_vPosition, aDirs[i]);
            if (pProjectile) {
                pProjectile->SetUp(m_pShooter, 0, m_iLevel);
            }
        }
    }

    m_iFlareState = 2;
    StopEffects();
    m_oRings.Start(m_vPosition);
    IgniteNearby(5.0f);
    if (ASoundManager::IsSingletonCreated() == TTRUE)
        ASoundManager::ms_pSingleton->PlayCue3D(0x70, m_vPosition.AsVector3(), -1.0f);
}

void AProjectileFlare::StopEffects()
{
    if (m_pFlame) {
        m_pFlame->Reset();
        m_pFlame = TNULL;
    }
    if (m_pFlameEffect) {
        m_pFlameEffect->Kill();
        m_pFlameEffect = TNULL;
    }
    if (m_pEffect1) {
        m_pEffect1->StopEmitting(0, 1);
        m_pEffect1 = TNULL;
    }
    if (m_pEffect2) {
        m_pEffect2->StopEmitting(0, 1);
        m_pEffect2 = TNULL;
    }
}

void AProjectileFlare::SpawnExplosion()
{
    if ((m_iLevel == 1 && m_iCharged != 0) || m_iLevel == 2) {
        // Type 0xC is an AProjectileFlareFalling: this store lands on its
        // m_iFalling (0x40, m_pShooter's place in a flare).
        AProjectileFlare *pProjectile = (AProjectileFlare *)AProjectileManager::ms_pSingleton->Fire(0xC, m_vPosition, TVector4::VEC_ZERO);
        if (pProjectile)
            pProjectile->m_pShooter = m_pShooter;
    }
}

void AProjectileFlare::IgniteNearby(TFLOAT a_fRadius)
{
    TVector4 vPosition(m_vPosition);
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&vPosition, a_fRadius, &uiCount,
                                                                         TNULL, 0, 500, 0);

    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&APropIgnitableBreakable::ms_oClass) ||
            apFound[i].m_pEntity->IsA(&APropInteractable::ms_oClass)) {
            apFound[i].m_pEntity->HandleMessage(static_cast<TObject *>(this), 6, &vPosition);
        } else if (apFound[i].m_pEntity->IsA(&AEnemy::ms_oClass)) {
            // The search result points at the ANTCharEntity part of the
            // enemy, whose AEnemy owner sits 0x10 before it.
            ANTWorldEntity &rEntity = *apFound[i].m_pEntity;
            AEnemy &rEnemy = static_cast<AEnemy &>(rEntity);
            // A stunned or otherwise busy enemy is only lit when slot 85
            // returns something.
            if ((rEnemy.IsKnockedDown() == 0 && rEnemy.IsResized() == 0 &&
                 rEnemy.IsResizing() == 0) ||
                rEnemy.GetPhasedOut() != 0) {
                rEnemy.HandleMessage(static_cast<TObject *>(this), 6, &vPosition);
            }
        }
    }
}

void AProjectileFlare::Finish()
{
    AProjectile::Finish();
    m_oShadow.Stop();
    m_pShooter = TNULL;
    m_iFlareState = 0;
}

void AProjectileFlare::OnLifeTimeEnd()
{
    StopEffects();
    if (m_oRings.IsActive() != 0)
        m_oRings.Stop();
    Finish();
}

TFLOAT AProjectileFlare::GetShadowHeight()
{
    if (m_iFlareState == 2)
        return m_oRings.m_oRing.GetSize();
    return 1.5625f;
}

inline TBOOL AFlareCollisionFunctor::HitNonSolidObject(ACollisionObject *a_pHit)
{
    TClass *pTriggerClass = &APropTrigger::ms_oClass;
    if (a_pHit->m_pOwner->GetClass()->IsA(pTriggerClass)) {
        TObject &rObject = *a_pHit->m_pOwner;
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        rEntity.OnTouched(*static_cast<TObject *>(m_pOwner), TNULL, TNULL, TNULL);
    }
    return TFALSE;
}


// Stand-in for a stripped function: its -1.0f sits after GetShadowHeight's constant,
// before the vtables.
static TSTRIPPED void AProjectileFlare_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
