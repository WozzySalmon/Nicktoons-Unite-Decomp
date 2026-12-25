// Unit 0x7F16F954-0x7F17031C (was game/AProjectileCrockerSeekerMissile.cpp):
// AProjectileCrockerSeekerMissile (include/game/AProjectileCrockerSeekerMissile.h).
#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileCrockerSeekerMissile.h"
#include "game/ACalamitous.h"
#include "game/APlayerEntity.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"
#include "game/AAxisFrame.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 g_strCrockerstarseeker;

extern TPString8 g_strCrockerstarseekerExplosion;

extern TPString8 g_strCrockerstarseekerPuff;

extern TPString8 g_strCrockerstarseekerTrail;

extern TINT g_uiProjectileHitMask __asm__("g_uiProjectileHitMask");

extern const TFLOAT g_fEpsilon;

TDEFINE_CLASS(AProjectileCrockerSeekerMissile, AProjectile, 0x10000, 16);

AProjectileCrockerSeekerMissile::AProjectileCrockerSeekerMissile()
    : AProjectile(0x1A)
{
}

AProjectileCrockerSeekerMissile::~AProjectileCrockerSeekerMissile() {}

void AProjectileCrockerSeekerMissile::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_fFlyTime = 0.0f;
    m_fTrailTime = 0.0f;
    m_vPosition = a_rUnk10;
    m_vVelocity = a_rUnk20;
    m_iActive = 1;
    ResetLifeTime();

    TVector4 oDirection(m_vVelocity);
    oDirection.Normalise();
    m_pEffect2 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strCrockerstarseekerTrail, m_vPosition, oDirection, TTRUE);
    m_pEffect1 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strCrockerstarseeker, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pEffect1) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pEffect1)->GetEmitter(g_strCrockerstarseeker);
        m_pParticle = pObj->EmitOne();
        if (m_pParticle) {
            m_pParticle->m_fSize = 1.0f;
            m_pParticle->m_vPosition = m_vPosition;
        }
    } else {
        m_pParticle = TNULL;
    }
}

// The object a hit found, as a player (the caller tests IsA first). Casting a
// reference parameter leaves out the pointer cast's null test.
static inline APlayerEntity &AsPlayer(TObject &a_rObject) { return static_cast<APlayerEntity &>(a_rObject); }

void AProjectileCrockerSeekerMissile::Update(TFLOAT a_fDeltaTime)
{
    TVector4 oVector(m_pTarget->m_vTranslation);
    TVector4 *pVector = m_pTarget->GetHalfSize();
    oVector.y -= pVector->y * 0.5f;

    m_fTrailTime += a_fDeltaTime;
    if (m_fTrailTime > 0.25f)
        StartHoming(oVector);
    TFLOAT fAngle = 450.0f;
    UpdateHoming(a_fDeltaTime, fAngle * 0.0174532942f, 10.0f, oVector, 8.0f);

    TVector4 oPrevious(m_vPosition);
    AProjectile::Update(a_fDeltaTime);

    if (m_pEffect2) {
        m_pEffect2->m_vPosition = m_vPosition;
    }
    if (m_pParticle) {
        m_pParticle->m_vPosition = m_vPosition;
    }

    TVector4 oDirection = m_vPosition - oPrevious;
    oDirection.Normalise();
    TFLOAT fDistance = TVector4::Distance(oPrevious, m_vPosition);
    // CONSTLOCAL: the function matches only with this constant in a local; the
    // name is a guess.
    TINT iMask = ~0x293;
    if (g_fEpsilon < fDistance) {
        ACollisionHitList oHits;

        ACollisionObject *pRayHit = ACollisionManager2::ms_pSingleton->CollideRay(
            oPrevious, oDirection, fDistance, &oHits, m_pShooter->m_pCollision,
            TNULL, 0, iMask, g_uiProjectileHitMask);
        if (pRayHit) {
            if (!pRayHit->m_pOwner->IsA(&ACalamitous::ms_oClass)) {
                if (pRayHit->m_pOwner->IsA(&APlayerEntity::ms_oClass)) {
                    TVector4 oHit = oPrevious + oDirection * fDistance;
                    AsPlayer(*pRayHit->m_pOwner).HandleMessage(static_cast<TObject *>(m_pShooter), 0x5A, &oHit);
                }
                Finish();
            }
        }
    }

    m_fFlyTime += a_fDeltaTime;
    if (m_fFlyTime > g_pBossData->m_pTuning->m_fSeekerMissileTime)
        Finish();
}

void AProjectileCrockerSeekerMissile::Finish()
{
    AParticleManager::ms_pSingleton->StartEffect(g_strCrockerstarseekerExplosion, m_vPosition, TVector4::VEC_NEGY, TTRUE);
    AParticleManager::ms_pSingleton->StartEffect(g_strCrockerstarseekerPuff, m_vPosition, TVector4::VEC_NEGY, TTRUE);

    if (m_pEffect2) {
        ((AParticleSystemGeneric *)m_pEffect2)->StopEmitting(0, 1);
        m_pEffect2 = TNULL;
    }
    if (m_pParticle) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
    }
    if (m_pEffect1) {
        m_pEffect1->Kill();
        m_pEffect1 = TNULL;
    }
    AProjectile::Finish();
}

void AProjectileCrockerSeekerMissile::OnLifeTimeEnd()
{
    Finish();
}

AHomingMissile::AHomingMissile()
{
    m_iHoming = 0;
}

AProjectileCrockerSeekerMissile *AHomingMissile::GetMissile()
{
    return static_cast<AProjectileCrockerSeekerMissile *>(this);
}

void AHomingMissile::StartHoming(const TVector4 &a_rVector)
{
    if (m_iHoming == 0) {
        GetPitchAndYaw(&m_fPitch, &m_fYaw, GetMissile()->m_vVelocity, a_rVector,
                    GetMissile()->m_vPosition);
        m_iHoming = 1;
    }
}

void AHomingMissile::UpdateHoming(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, const TVector4 &a_rVector, TFLOAT a_f4)
{
    if (m_iHoming != 0) {
        TVector4 oVector(GetMissile()->m_vVelocity);
        SteerTo(&m_fPitch, &m_fYaw, oVector, a_f1, a_f2, a_rVector,
                    GetMissile()->m_vPosition, a_f3, a_f4);
        GetMissile()->m_vVelocity = oVector;
    }
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AProjectileCrockerSeekerMissile_StrippedConstant()
{
    return -1.0f;
}
