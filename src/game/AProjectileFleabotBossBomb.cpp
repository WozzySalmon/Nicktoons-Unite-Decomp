// Unit 0x7F1720E8-0x7F172DD0 (was game/AProjectileFleabotBossBomb.cpp):
// AProjectileFleabotBossBomb (include/game/AProjectileFleabotBossBomb.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/ASoundManager.h"
#include "game/AAnimatableObject.h"
#include "game/AProjectileFleabotBossBomb.h"
#include "game/ANTCharEntity.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/APropPlatform.h"
#include "game/AShield.h"
#include "game/ABossData.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 g_strFleabotbossBall;
extern TPString8 g_strFleabotbossBallImpact;
extern TPString8 g_strFleabotbossBallTrail;
extern TPString8 g_strFleabotbossExplosionSparks;
extern const TUINT32 g_uiProjectileHitMask;
extern const TFLOAT g_fPi;

TDEFINE_CLASS(AProjectileFleabotBossBomb, AProjectile, 0x10000, 16);

AProjectileFleabotBossBomb::AProjectileFleabotBossBomb()
    : AProjectile(0x19), m_pHolder(TNULL), m_pEffect(TNULL), m_iAttachedToBone(0), m_iBone(-1),
      m_fSize(-1.0f), m_oShadow(this, 0xF48723FF, 3.0f), m_pImpactEffect(TNULL)
{
    m_apParticles[0] = TNULL;
    m_apParticles[1] = TNULL;
}

AProjectileFleabotBossBomb::~AProjectileFleabotBossBomb()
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

void AProjectileFleabotBossBomb::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();

    m_fSize = 0.0f;
    m_pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strFleabotbossBall, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pEffect) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pEffect)->GetEmitter(g_strFleabotbossBall);
        for (TINT i = 0; i <= 1; i++) {
            m_apParticles[i] = pObj->EmitOne();
            if (m_apParticles[i] == TNULL)
                continue;

            m_apParticles[i]->m_vPosition = a_rcPosition;
            m_apParticles[i]->m_fSize = m_fSize;
            SetRotation(m_apParticles[i], 0.0f, 0.0f, (TFLOAT)i * g_fPi);
        }

        if (m_apParticles[0])
            SetAngularSpeed(m_apParticles[0], 0.0f, 0.0f, g_fPi);
        if (m_apParticles[1])
            SetAngularSpeed(m_apParticles[1], 0.0f, 0.0f, -g_fPi);
    }

    m_oShadow.Start();
}

void AProjectileFleabotBossBomb::Launch(const TVector4 &a_rVelocity)
{
    m_vVelocity = a_rVelocity;
    m_iAttachedToBone = 0;
    m_pImpactEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strFleabotbossBallTrail, m_vPosition, TVector4::VEC_NEGY, TTRUE);
    m_fSize = 1.0f;
    if (m_pEffect)
        m_fSize = ((AParticleSystemGeneric *)m_pEffect)->GetEmitter(g_strFleabotbossBall)->m_pData->m_pType->m_afSize[1];

    for (TINT i = 0; i <= 1; i++) {
        if (m_apParticles[i])
            m_apParticles[i]->m_fSize = m_fSize;
    }
}

void AProjectileFleabotBossBomb::Finish()
{
    if (m_iActive == 0)
        return;

    m_oShadow.Stop();
    for (TINT i = 0; i <= 1; i++) {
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
    m_pHolder = TNULL;
    m_iBone = -1;
    m_iAttachedToBone = 0;
}

void AProjectileFleabotBossBomb::OnLifeTimeEnd()
{
    Finish();
}

// The shadow is showing (it holds a particle).
static inline TBOOL HasParticle(const AProjectileShadow &a_rShadow)
{
    return a_rShadow.m_pParticle != TNULL;
}

void AProjectileFleabotBossBomb::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    if (m_iAttachedToBone != 0) {
        TFLOAT fMax = 1.0f;
        m_fSize += a_fDeltaTime;
        if (m_pEffect)
            fMax = ((AParticleSystemGeneric *)m_pEffect)->GetEmitter(g_strFleabotbossBall)->m_pData->m_pType->m_afSize[1];
        if (fMax < m_fSize)
            m_fSize = fMax;

        TMatrix44 oMatrix;
        m_pHolder->m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iBone, oMatrix);
        m_vPosition = oMatrix.GetTranslation();
        for (TINT i = 0; i <= 1; i++) {
            if (m_apParticles[i]) {
                m_apParticles[i]->m_vPosition = m_vPosition;
                m_apParticles[i]->m_fSize = m_fSize;
            }
        }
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
        // A variable in the original, as in AProjectileGruntBomb (where the
        // mask depends on the owner): a literal loads in a different order.
        TINT iMask = -0x93;
        ACollisionHitList oHits;

        ACollisionObject *pResult = ACollisionManager2::ms_pSingleton->CollideRay(
            vStart, vDirection, fDistance, &oHits, m_pHolder->m_pCollision, TNULL, 0, iMask, g_uiProjectileHitMask);
        if (pResult) {
            TVector4 vSound = vStart + vDirection * fDistance;
            ASoundManager::ms_pSingleton->PlayCue3D(0x10A, *(const TVector3 *)&vSound, -1.0f);

            if (pResult->m_pOwner->IsA(&ANTCharEntity::ms_oClass)) {
                TObject &rObject = *pResult->m_pOwner;
                ANTCharEntity &rEntity = static_cast<ANTCharEntity &>(rObject);
                if (rEntity.GetPhasedOut() == 0)
                    rEntity.HandleMessage(m_pHolder ? static_cast<TObject *>(m_pHolder) : TNULL, 0x56, &vSound);
            } else if (pResult->m_pOwner->IsA(&AShield::ms_oClass)) {
                TObject &rObject = *pResult->m_pOwner;
                ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
                rEntity.HandleMessage(m_pHolder ? static_cast<TObject *>(m_pHolder) : TNULL, 0x56, &vSound);
            }

            AParticleManager::ms_pSingleton->StartEffect(g_strFleabotbossExplosionSparks, vSound, TVector4::VEC_NEGY, TTRUE);

            ACollisionHitListIterator oIt(0, (ACollisionHitList *)TNULL);
            oIt = oHits.Begin();
            while (oIt != oHits.End()) {
                ACollisionHitRecord &rHit = oIt.m_pHits->m_aHits[oIt.m_iIndex];
                ANTWorldEntity *pEntity = (ANTWorldEntity *)rHit.m_iEntity;
                if (pEntity == TNULL || pEntity->IsA(&APropPlatform::ms_oClass)) {
                    AShockwaveManager::ms_pSingleton->StartShockwave(static_cast<ANTCharEntity *>(m_pHolder), 0x56, &vSound, 2, 2.0f,
                                              ABossData::ms_pSingleton->m_pEffects->m_fGrenadeShockwave1,
                                              ABossData::ms_pSingleton->m_pEffects->m_fGrenadeShockwave2,
                                              ABossData::ms_pSingleton->m_pEffects->m_fGrenadeShockwave3);
                    AParticleManager::ms_pSingleton->StartEffect(g_strFleabotbossBallImpact, vSound, TVector4::VEC_NEGY, TTRUE);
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

TFLOAT AProjectileFleabotBossBomb::StrippedNegOne() { return -1.0f; }
