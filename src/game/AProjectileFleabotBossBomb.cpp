// Unit 0x7F1720E8-0x7F172DD0 (was game/Unk7F1720E8.cpp):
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
#include "game/ACollisionHitView.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 lbl_80196FD4;
extern TPString8 lbl_80196FD8;
extern TPString8 lbl_80196FDC;
extern TPString8 lbl_80196FE8;
extern const TUINT32 lbl_80198068;
extern const TFLOAT lbl_801984C8;

TDEFINE_CLASS(AProjectileFleabotBossBomb, AProjectile, 0x10000, 16);

AProjectileFleabotBossBomb::AProjectileFleabotBossBomb()
    : AProjectile(0x19), m_pUnk40(TNULL), m_pUnk44(TNULL), m_iUnk50(0), m_iUnk54(-1),
      m_fUnk58(-1.0f), m_oUnk60(this, 0xF48723FF, 3.0f), m_pUnk5C(TNULL)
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
        a_pParticle->m_vUnk40.z = a_fZ;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vUnk40.x = a_fX;
        a_pParticle->m_vUnk40.y = a_fY;
        a_pParticle->m_vUnk40.z = a_fZ;
    }
}

static inline void SetUnk30(AParticle *a_pParticle, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    TUINT32 uiFlags = a_pParticle->m_uiFlags;
    if (uiFlags & 0x1) {
        a_pParticle->m_vUnk30.z = a_fZ;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vUnk30.x = a_fX;
        a_pParticle->m_vUnk30.y = a_fY;
        a_pParticle->m_vUnk30.z = a_fZ;
    }
}

void AProjectileFleabotBossBomb::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    ResetLifeTime();

    m_fUnk58 = 0.0f;
    m_pUnk44 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        lbl_80196FD4, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk44) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pUnk44)->GetEmitter(lbl_80196FD4);
        for (TINT i = 0; i <= 1; i++) {
            m_apParticles[i] = pObj->EmitOne();
            if (m_apParticles[i] == TNULL)
                continue;

            m_apParticles[i]->m_vUnk10 = a_rUnk10;
            m_apParticles[i]->m_fUnk5C = m_fUnk58;
            SetRotation(m_apParticles[i], 0.0f, 0.0f, (TFLOAT)i * lbl_801984C8);
        }

        if (m_apParticles[0])
            SetUnk30(m_apParticles[0], 0.0f, 0.0f, lbl_801984C8);
        if (m_apParticles[1])
            SetUnk30(m_apParticles[1], 0.0f, 0.0f, -lbl_801984C8);
    }

    m_oUnk60.Start();
}

void AProjectileFleabotBossBomb::Launch(const TVector4 &a_rUnk20)
{
    m_vUnk20 = a_rUnk20;
    m_iUnk50 = 0;
    m_pUnk5C = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        lbl_80196FDC, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
    m_fUnk58 = 1.0f;
    if (m_pUnk44)
        m_fUnk58 = ((AParticleSystemGeneric *)m_pUnk44)->GetEmitter(lbl_80196FD4)->m_pUnkC->m_pUnk4->m_afSize[1];

    for (TINT i = 0; i <= 1; i++) {
        if (m_apParticles[i])
            m_apParticles[i]->m_fUnk5C = m_fUnk58;
    }
}

void AProjectileFleabotBossBomb::Finish()
{
    if (m_iUnk30 == 0)
        return;

    m_oUnk60.Stop();
    for (TINT i = 0; i <= 1; i++) {
        if (m_apParticles[i]) {
            m_apParticles[i]->Reset();
            m_apParticles[i] = TNULL;
        }
    }
    if (m_pUnk44) {
        m_pUnk44->Kill();
        m_pUnk44 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->StopEmitting(0, 1);
        m_pUnk5C = TNULL;
    }
    AProjectile::Finish();
    m_pUnk40 = TNULL;
    m_iUnk54 = -1;
    m_iUnk50 = 0;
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
    if (m_iUnk30 == 0)
        return;

    if (m_iUnk50 != 0) {
        TFLOAT fMax = 1.0f;
        m_fUnk58 += a_fDeltaTime;
        if (m_pUnk44)
            fMax = ((AParticleSystemGeneric *)m_pUnk44)->GetEmitter(lbl_80196FD4)->m_pUnkC->m_pUnk4->m_afSize[1];
        if (fMax < m_fUnk58)
            m_fUnk58 = fMax;

        TMatrix44 oMatrix;
        m_pUnk40->m_pAnimD0->GetModelRef()->GetBoneMatrix(m_iUnk54, oMatrix);
        m_vUnk10 = oMatrix.GetTranslation();
        for (TINT i = 0; i <= 1; i++) {
            if (m_apParticles[i]) {
                m_apParticles[i]->m_vUnk10 = m_vUnk10;
                m_apParticles[i]->m_fUnk5C = m_fUnk58;
            }
        }
        ResetLifeTime();
    } else {
        m_vUnk20.y += a_fDeltaTime * 13.0f;
        TVector4 vStart = m_vUnk10;
        TVector4 vDirection = m_vUnk20;
        vDirection.Normalise();
        AProjectile::Update(a_fDeltaTime);

        if (m_apParticles[0])
            m_apParticles[0]->m_vUnk10 = m_vUnk10;
        if (m_apParticles[1])
            m_apParticles[1]->m_vUnk10 = m_vUnk10;
        if (m_pUnk5C)
            m_pUnk5C->m_vPosition = m_vUnk10;

        TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);
        // A variable in the original, as in AProjectileGruntBomb (where the
        // mask depends on the owner): a literal loads in a different order.
        TINT iMask = -0x93;
        ACollisionHitList oHits;

        ACollisionHitView *pResult = (ACollisionHitView *)ACollisionManager2::ms_pSingleton->CollideRay(
            vStart, vDirection, fDistance, &oHits, m_pUnk40->m_pCollision, TNULL, 0, iMask, lbl_80198068);
        if (pResult) {
            TVector4 vSound = vStart + vDirection * fDistance;
            ASoundManager::ms_pSingleton->PlayCue3D(0x10A, *(const TVector3 *)&vSound, -1.0f);

            if (pResult->m_pUnk34->IsA(&ANTCharEntity::ms_oClass)) {
                TObject &rObject = *pResult->m_pUnk34;
                ANTCharEntity &rEntity = static_cast<ANTCharEntity &>(rObject);
                if (rEntity.GetPhasedOut() == TNULL)
                    rEntity.HandleMessage(m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL, 0x56, &vSound);
            } else if (pResult->m_pUnk34->IsA(&AShield::ms_oClass)) {
                TObject &rObject = *pResult->m_pUnk34;
                ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
                rEntity.HandleMessage(m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL, 0x56, &vSound);
            }

            AParticleManager::ms_pSingleton->StartEffect(lbl_80196FE8, vSound, TVector4::VEC_NEGY, TTRUE);

            ACollisionHitListIterator oIt(0, (ACollisionHitList *)TNULL);
            oIt = oHits.Begin();
            while (oIt != oHits.End()) {
                ACollisionHitRecord &rHit = oIt.m_pHits->m_aHits[oIt.m_iIndex];
                ANTWorldEntity *pEntity = (ANTWorldEntity *)rHit.m_iUnk10;
                if (pEntity == TNULL || pEntity->IsA(&APropPlatform::ms_oClass)) {
                    AShockwaveManager::ms_pSingleton->StartShockwave(static_cast<ANTCharEntity *>(m_pUnk40), 0x56, &vSound, 2, 2.0f,
                                              g_pUnk80195B1C->m_pUnk10->m_fUnk64,
                                              g_pUnk80195B1C->m_pUnk10->m_fUnk68,
                                              g_pUnk80195B1C->m_pUnk10->m_fUnk6C);
                    AParticleManager::ms_pSingleton->StartEffect(lbl_80196FD8, vSound, TVector4::VEC_NEGY, TTRUE);
                    break;
                }
                ++oIt;
            }
            Finish();
            return;
        }
    }

    if (HasParticle(m_oUnk60) == TTRUE)
        m_oUnk60.UpdateBelowOwner();
}

TFLOAT AProjectileFleabotBossBomb::StrippedNegOne() { return -1.0f; }
