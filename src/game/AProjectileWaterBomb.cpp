// Unit 0x7F175460-0x7F175D88 (was game/AProjectileWaterBomb.cpp):
// AProjectileWaterBomb (include/game/AProjectileWaterBomb.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileWaterBomb.h"
#include "game/ACalamitous.h"
#include "game/ANTCharEntity.h"
#include "game/ASoundManager.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "game/AWaterSplashManager.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 g_strGruntBall;
extern TPString8 g_strGruntBallTrail;
extern const TUINT32 g_uiProjectileHitMask;
extern const TFLOAT g_fPi;

TDEFINE_CLASS(AProjectileWaterBomb, AProjectile, 0x10000, 16);

AProjectileWaterBomb::AProjectileWaterBomb()
    : AProjectile(0x1E), m_pSplashEffect1(TNULL), m_pSplashEffect2(TNULL),
      m_oShadow(this, 0xF4A023FF, 3.0f)
{
    m_apSprayParticles[1] = m_apSprayParticles[0] = TNULL;
    m_fTime = 0.0f;
}

AProjectileWaterBomb::~AProjectileWaterBomb() {}

// Set a particle's angles (m_vUnk40) or its 0x30 vector, unless its flags
// say otherwise: bit 0 takes z only, bit 2 keeps the old values. The zeros
// are parameters (loaded once, before the flag test), and ProDG emits the
// three stores in reverse order (z, y, x).
static inline void SetRotation(AParticle *a_pParticle, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    TUINT32 uiFlags = a_pParticle->m_uiFlags;
    if (uiFlags & 0x1) {
        a_pParticle->m_vAngles.z = a_fZ;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vAngles.x = a_fX;
        a_pParticle->m_vAngles.y = a_fY;
        a_pParticle->m_vAngles.z = a_fZ;
    }
}

static inline void SetAngularSpeed(AParticle *a_pParticle, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    TUINT32 uiFlags = a_pParticle->m_uiFlags;
    if (uiFlags & 0x1) {
        a_pParticle->m_vAngularSpeed.z = a_fZ;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vAngularSpeed.x = a_fX;
        a_pParticle->m_vAngularSpeed.y = a_fY;
        a_pParticle->m_vAngularSpeed.z = a_fZ;
    }
}

void AProjectileWaterBomb::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_fTime = 0.0f;
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();

    m_pSplashEffect1 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(g_strGruntBall, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pSplashEffect1) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pSplashEffect1)->GetEmitter(g_strGruntBall);
        for (TINT i = 0; i <= 1; i++) {
            m_apSprayParticles[i] = pObj->EmitOne();
            if (m_apSprayParticles[i] == TNULL)
                continue;

            m_apSprayParticles[i]->m_vPosition = a_rcPosition;
            SetRotation(m_apSprayParticles[i], 0.0f, 0.0f, (TFLOAT)i * g_fPi);
        }
    }

    if (m_apSprayParticles[0])
        SetAngularSpeed(m_apSprayParticles[0], 0.0f, 0.0f, g_fPi);
    if (m_apSprayParticles[1])
        SetAngularSpeed(m_apSprayParticles[1], 0.0f, 0.0f, -g_fPi);

    m_oShadow.Start();
    m_pSplashEffect2 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(g_strGruntBallTrail, m_vPosition, TVector4::VEC_NEGY, TTRUE);
}

void AProjectileWaterBomb::Finish()
{
    if (m_iActive == 0)
        return;

    m_oShadow.Stop();
    for (TINT i = 0; i <= 1; i++) {
        if (m_apSprayParticles[i]) {
            m_apSprayParticles[i]->Reset();
            m_apSprayParticles[i] = TNULL;
        }
    }
    if (m_pSplashEffect1) {
        m_pSplashEffect1->Kill();
        m_pSplashEffect1 = TNULL;
    }
    if (m_pSplashEffect2) {
        m_pSplashEffect2->StopEmitting(0, 1);
        m_pSplashEffect2 = TNULL;
    }
    AWaterSplashManager::ms_pSingleton->StartSplash(m_vPosition, TVector4::VEC_NEGY, 0, 2.0f);
    AProjectile::Finish();
}

void AProjectileWaterBomb::OnLifeTimeEnd()
{
    Finish();
}

// The shadow is showing (it holds a particle).
static inline TBOOL HasParticle(const AProjectileShadow &a_rShadow)
{
    return a_rShadow.m_pParticle != TNULL;
}

void AProjectileWaterBomb::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    m_fTime += a_fDeltaTime;
    if (m_fTime > 5.0f) {
        Finish();
        return;
    }

    m_vVelocity.y += a_fDeltaTime * 13.0f;
    TVector4 vStart = m_vPosition;
    TVector4 vDirection = m_vVelocity;
    vDirection.Normalise();
    AProjectile::Update(a_fDeltaTime);

    if (m_apSprayParticles[0])
        m_apSprayParticles[0]->m_vPosition = m_vPosition;
    if (m_apSprayParticles[1])
        m_apSprayParticles[1]->m_vPosition = m_vPosition;
    if (m_pSplashEffect2)
        m_pSplashEffect2->m_vPosition = m_vPosition;

    TFLOAT fDistance = TVector4::Distance(vStart, m_vPosition);
    ACollisionHitList oHits;

    ACollisionObject *pResult = ACollisionManager2::ms_pSingleton->CollideRay(
        vStart, vDirection, fDistance, &oHits, m_pThrower->m_pCollision, TNULL, 0, -0x93, g_uiProjectileHitMask);
    if (pResult != TNULL && !pResult->m_pOwner->IsA(&ACalamitous::ms_oClass)) {
        TVector4 vSound = vStart + vDirection * fDistance;
        ASoundManager::ms_pSingleton->PlayCue3D(0x10A, *(const TVector3 *)&vSound, -1.0f);

        if (pResult->m_pOwner->IsA(&ANTCharEntity::ms_oClass)) {
            TObject &rObject = *pResult->m_pOwner;
            ANTCharEntity &rEntity = static_cast<ANTCharEntity &>(rObject);
            if (rEntity.GetPhasedOut() == 0) {
                rEntity.HandleMessage(m_pThrower ? static_cast<TObject *>(m_pThrower) : TNULL, 0x63, &vSound);
            }
        }
        Finish();
        return;
    }

    if (HasParticle(m_oShadow) == TTRUE)
        m_oShadow.UpdateBelowOwner();
}

TFLOAT AProjectileWaterBomb::UnkStripped1() { return -1.0f; }
TFLOAT AProjectileWaterBomb::UnkStripped2() { return 0.0f; }
