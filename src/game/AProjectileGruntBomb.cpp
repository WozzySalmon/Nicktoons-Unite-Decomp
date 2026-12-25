// Unit 0x7F185EE4-0x7F186D10 (was game/AProjectileGruntBomb.cpp): AProjectileGruntBomb
// (include/game/AProjectileGruntBomb.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TRef.h"
#include "game/AAnimatableObject.h"
#include "game/APlayerEntity.h"
#include "game/ANTCharEntity.h"
#include "game/AShield.h"
#include "game/APropPlatform.h"
#include "game/ASoundManager.h"
#include "game/AProjectileGruntBomb.h"
#include "game/AParticleManager.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/ANTWorldEntity.h"

// Pooled names filled in by a TPString8Initialiser table.
extern TPString8 g_strExplosionSparks;
extern TPString8 g_strGruntBall;
extern TPString8 g_strGruntBallTrail;
extern const TUINT32 g_uiProjectileHitMask;
extern const TFLOAT g_fPi;

TDEFINE_CLASS(AProjectileGruntBomb, AProjectile, 0x10000, 16);

AProjectileGruntBomb::AProjectileGruntBomb()
    : AProjectile(0), m_pShooter(TNULL), m_pEffect(TNULL), m_iTrailActive(0), m_iBone(-1),
      m_fPhase(-1.0f), m_pImpactEffect(TNULL), m_oShadow(this, 0xF4A023FF, 3.0f)
{
    m_iSound = -1;
    m_iSoundPlaying = 0;
    m_fSoundPitch = 0.0f;
    m_apParticles[0] = TNULL;
    m_apParticles[1] = TNULL;
}

AProjectileGruntBomb::~AProjectileGruntBomb()
{
}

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

void AProjectileGruntBomb::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();

    m_fPhase = 0.0f;
    m_pEffect = static_cast<AParticleSystemGeneric *>(AParticleManager::ms_pSingleton->StartEffect(g_strGruntBall, TVector4::VEC_ZERO,
                                                        TVector4::VEC_NEGY, TTRUE));
    if (m_pEffect) {
        AParticleEmitter *pEffect = ((AParticleSystemGeneric *)m_pEffect)->GetEmitter(g_strGruntBall);
        for (TINT i = 0; i <= 1; i++) {
            m_apParticles[i] = pEffect->EmitOne();
            if (m_apParticles[i] == TNULL)
                continue;

            m_apParticles[i]->m_vPosition = a_rcPosition;
            m_apParticles[i]->m_fSize = m_fPhase;
            SetRotation(m_apParticles[i], 0.0f, 0.0f, (TFLOAT)i * g_fPi);
        }
    }

    if (m_apParticles[0])
        SetAngularSpeed(m_apParticles[0], 0.0f, 0.0f, g_fPi);
    if (m_apParticles[1])
        SetAngularSpeed(m_apParticles[1], 0.0f, 0.0f, -g_fPi);

    m_oShadow.Start();
    SetFuseSound(TTRUE);
}

void AProjectileGruntBomb::Launch(const TVector4 &a_rVelocity)
{
    m_vVelocity = a_rVelocity;
    m_iTrailActive = 0;
    m_pImpactEffect = static_cast<AParticleSystemGeneric *>(AParticleManager::ms_pSingleton->StartEffect(g_strGruntBallTrail, m_vPosition,
                                                        TVector4::VEC_NEGY, TTRUE));
    SetFuseSound(TFALSE);
}

void AProjectileGruntBomb::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileGruntBomb::Finish()
{
    SetFuseSound(TFALSE);
    if (m_iActive == 0)
        return;

    m_oShadow.Stop();
    for (TINT i = 0; i < 2; ++i) {
        if (m_apParticles[i]) {
            m_apParticles[i]->Reset();
            m_apParticles[i] = TNULL;
        }
    }
    if (m_pEffect) {
        m_pEffect->Kill();
        m_pEffect = TNULL;
    }
    if (m_pImpactEffect) {
        m_pImpactEffect->StopEmitting(0, 1);
        m_pImpactEffect = TNULL;
    }
    AProjectile::Finish();
    m_pShooter = TNULL;
    m_iBone = -1;
    m_iTrailActive = 0;
}

// The shadow is showing (it holds a particle).
static inline TBOOL HasParticle(const AProjectileShadow &a_rShadow)
{
    return a_rShadow.m_pParticle != TNULL;
}

void AProjectileGruntBomb::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    if (m_iTrailActive != 0) {
        m_fPhase += a_fDeltaTime;
        if (m_fPhase > 1.0f)
            m_fPhase = 1.0f;

        TMatrix44 oMatrix;
        m_pShooter->m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iBone, oMatrix);
        m_vPosition = oMatrix.GetTranslation();
        for (TINT i = 0; i <= 1; i++) {
            if (m_apParticles[i]) {
                m_apParticles[i]->m_vPosition = m_vPosition;
                m_apParticles[i]->m_fSize = m_fPhase;
            }
        }
        UpdateFusePitch(a_fDeltaTime);
        ResetLifeTime();
    } else {
        m_vVelocity.y += a_fDeltaTime * 13.0f;
        TVector4 vStart = m_vPosition;
        TVector4 vDirection = m_vVelocity;
        vDirection.Normalise();
        AProjectile::Update(a_fDeltaTime);

        if (m_apParticles[0])
            m_apParticles[0]->m_vPosition = m_vPosition;
        if (m_apParticles[1])
            m_apParticles[1]->m_vPosition = m_vPosition;
        if (m_pImpactEffect)
            m_pImpactEffect->m_vPosition = m_vPosition;

        TFLOAT fDistance = TVector4::Distance(vStart, m_vPosition);
        TINT iMask;
        TINT iCode;
        if (m_pShooter->m_iPossessed != 0) {
            iMask = 0xC1;
            iCode = 0x2C;
        } else {
            iMask = -0x93;
            iCode = 0x3B;
        }

        ACollisionHitList oHits;

        ACollisionObject *pResult = ACollisionManager2::ms_pSingleton->CollideRay(
            vStart, vDirection, fDistance, &oHits, m_pShooter->m_pCollision, TNULL, 0, iMask, g_uiProjectileHitMask);
        if (pResult) {
            TVector4 vSound = vStart + vDirection * fDistance;
            ASoundManager::ms_pSingleton->PlayCue3D(0x10A, *(const TVector3 *)&vSound, -1.0f);

            if (pResult->m_pOwner->IsA(&ANTCharEntity::ms_oClass)) {
                TObject &rObject = *pResult->m_pOwner;
                ANTCharEntity &rEntity = static_cast<ANTCharEntity &>(rObject);
                if (rEntity.GetPhasedOut() == 0)
                    rEntity.HandleMessage(m_pShooter ? static_cast<TObject *>(m_pShooter) : TNULL, 0x3B, &vSound);
            } else if (pResult->m_pOwner->IsA(&AShield::ms_oClass)) {
                TObject &rObject = *pResult->m_pOwner;
                ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
                rEntity.HandleMessage(m_pShooter ? static_cast<TObject *>(m_pShooter) : TNULL, 0x3B, &vSound);
            }

            TVector4 vBack = vDirection;
            vBack.Set(-vBack.x, -vBack.y, -vBack.z, vBack.w);
            AParticleManager::ms_pSingleton->StartEffect(g_strExplosionSparks, vSound, vBack, TTRUE);

            ACollisionHitListIterator oIt(0, (ACollisionHitList *)TNULL);
            oIt = oHits.Begin();
            while (oIt != oHits.End()) {
                ACollisionHitRecord &rHit = oIt.m_pHits->m_aHits[oIt.m_iIndex];
                ANTWorldEntity *pEntity = (ANTWorldEntity *)rHit.m_iEntity;
                if (pEntity == TNULL || pEntity->IsA(&APropPlatform::ms_oClass)) {
                    AShockwaveManager::ms_pSingleton->StartShockwave(m_pShooter, iCode, &vSound, 0,
                                                             1.0f, 16.0f, -90.0f, 0.35f);
                    break;
                }
                ++oIt;
            }
            Finish();
            return;
        }
    }

    if (HasParticle(m_oShadow) == TTRUE)
        m_oShadow.UpdateBelowOwner();
}

void AProjectileGruntBomb::SetFuseSound(TBOOL a_bStart)
{
    if (a_bStart == 1) {
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        if (m_iSound == -1) {
            TINT iSound = pSound->PlayCue3D(0x10B, m_vPosition.AsVector3(), -1.0f);
            m_iSoundPlaying = a_bStart;
            m_iSound = iSound;
            pSound->SetCuePitch(iSound, 1.0f);
            m_fSoundPitch = pSound->GetCuePitch(m_iSound);
        }
    } else if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
        m_iSoundPlaying = 0;
    }
}

void AProjectileGruntBomb::UpdateFusePitch(TFLOAT a_fDeltaTime)
{
    if (m_iSoundPlaying == 1) {
        if (m_fSoundPitch < 3.0f) {
            TFLOAT fRemaining = 3.0f - m_fSoundPitch;
            TFLOAT fVolume = (1.0f / fRemaining) * a_fDeltaTime * 2.5f + m_fSoundPitch;
            m_fSoundPitch = fVolume;
            ASoundManager::ms_pSingleton->SetCuePitch(m_iSound, fVolume);
            return;
        }
        m_iSoundPlaying = 0;
    }
}

TFLOAT AProjectileGruntBomb::StrippedNegOne() { return -1.0f; }
