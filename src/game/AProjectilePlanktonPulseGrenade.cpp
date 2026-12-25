// Unit 0x7F175D88-0x7F1771B4: AProjectilePlanktonPulseGrenade
// (include/game/AProjectilePlanktonPulseGrenade.h).

#include <new>
// TTextureFactory.h supplies the two strings the header leaves in .rodata.
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ANamedAnimationSet.h"
#include "game/AModelInstance.h"
#include "game/ASoundManager.h"
#include "game/AAnimatableObjectView.h"
#include "game/APulseGrenadeTargetView.h"
#include "game/ACollisionManager2.h"
#include "game/ABossData.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/APropPlatform.h"
#include "game/AShield.h"
#include "game/ACollisionHitView.h"
#include "game/AProjectilePlanktonPulseGrenade.h"

extern TPString8 g_strAnimLoop __asm__("g_strAnimLoop");
extern TPString8 g_strFxLaserpulseeye __asm__("g_strFxLaserpulseeye");
extern TPString8 g_strPlanktonBallImpact __asm__("g_strPlanktonBallImpact");
extern TPString8 g_strPlanktonBallTrail __asm__("g_strPlanktonBallTrail");
extern TPString8 g_strPlanktonExplosionSparks __asm__("g_strPlanktonExplosionSparks");
extern AAnimatableObjectManagerView *g_pAnimatableObjectManager __asm__("_t10TSingleton1Z24AAnimatableObjectManager.ms_pSingleton");
extern T2GlobalAllocator g_oGlobalAllocator __asm__("g_oGlobalAllocator");
extern TINT g_uiProjectileHitMask __asm__("g_uiProjectileHitMask");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");
TFLOAT cosf(TFLOAT a_fValue) __asm__("cosf");

TDEFINE_CLASS(AProjectilePlanktonPulseGrenade, AProjectile, 0x10000, 16);

AProjectilePlanktonPulseGrenade::AProjectilePlanktonPulseGrenade()
    : AProjectile(0x1F),
      m_pShooter(TNULL),
      m_pPulse(TNULL),
      m_pFollowedAnimatable(TNULL),
      m_pPulseAnimation(TNULL),
      m_iTracksTarget(0),
      m_iBone(-1),
      m_fScale(-1.0f),
      m_pEffect(TNULL),
      m_oShadow(this, 0xF48723FF, 3.0f),
      m_fSpinTime(0.0f)
{
}

AProjectilePlanktonPulseGrenade::~AProjectilePlanktonPulseGrenade() {}

void AProjectilePlanktonPulseGrenade::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vPosition = a_rUnk10;
    m_vVelocity = a_rUnk20;
    m_iActive = 1;
    ResetLifeTime();
    AAnimatableObjectManagerView *pTable = g_pAnimatableObjectManager;
    void *pFound = pTable->FindType(&g_strFxLaserpulseeye);
    if (pFound == TNULL)
        m_pPulse = (AAnimatableObjectView *)pTable->CreateObjectFromModel("fx_laserpulseeye", 0, 0);
    else
        m_pPulse = (AAnimatableObjectView *)pTable->CreateObjectFromType(pFound, 0, 0);

    if (m_pPulse) {
        CreateAnimations();
        ((AAnimatableObject *)m_pPulse)->PlayAnimation(g_strAnimLoop);
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pPulse)->GetModelRef());
            oRef->SetFXBlendMode2();
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pPulse)->GetModelRef());
            oRef->m_iFlags |= 0x10;
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pPulse)->GetModelRef());
            oRef->SetFXMaterialFlag(1);
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pPulse)->GetModelRef());
            oRef->SetPosition(a_rUnk10);
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pPulse)->GetModelRef());
            AModelInstance *pModel = oRef;
            TVector4 *pVec = &pModel->m_vScale;
            pVec->x = 0.25f;
            pVec->y = 0.25f;
            pVec->z = 0.25f;
            pVec->w = 1.0f;
        }
        ((AAnimatableObject *)m_pPulse)->SetVisible(1);
    }

    m_fScale = 0.25f;
    m_fSpinTime = 0.0f;
    m_oShadow.Start();
}

void AProjectilePlanktonPulseGrenade::Launch(const TVector4 &a_rUnk20)
{
    m_vVelocity = a_rUnk20;
    m_iTracksTarget = 0;
    if (m_pPulse) {
        TRef<AModelInstance> oRef(((AAnimatableObject *)m_pPulse)->GetModelRef());
        AModelInstance *pModel = oRef;
        TVector4 *pVec = &pModel->m_vScale;
        pVec->x = 1.0f;
        pVec->y = 1.0f;
        pVec->z = 1.0f;
        pVec->w = 1.0f;
    }
    m_pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strPlanktonBallTrail, m_vPosition, TVector4::VEC_NEGY, TTRUE);
}

void AProjectilePlanktonPulseGrenade::Finish()
{
    if (m_iActive == 0)
        return;

    m_oShadow.Stop();
    if (m_pPulse) {
        {
            TRef<ANamedAnimationSet> oSet(m_pPulse->m_refNamedAnimations);
            oSet->RemoveAnimation(m_pPulseAnimation);
        }
        if (m_pPulseAnimation)
            delete m_pPulseAnimation;
        m_pPulseAnimation = TNULL;
        ((AAnimatableObject *)m_pPulse)->SetVisible(0);
        g_pAnimatableObjectManager->DestroyObject(m_pPulse);
        m_pPulse = TNULL;
    }
    if (m_pEffect) {
        m_pEffect->StopEmitting(0, 1);
        m_pEffect = TNULL;
    }
    AProjectile::Finish();
    m_pShooter = TNULL;
    m_pFollowedAnimatable = TNULL;
    m_iBone = -1;
    m_iTracksTarget = 0;
}

void AProjectilePlanktonPulseGrenade::OnLifeTimeEnd()
{
    Finish();
}

static inline void SetScale(TVector4 &a_rScale, TFLOAT a_fValue)
{
    a_rScale.Set(a_fValue, a_fValue, a_fValue, 1.0f);
}

static inline TBOOL HasParticle(const AProjectileShadow &a_rShadow)
{
    return a_rShadow.m_pParticle != TNULL;
}

void AProjectilePlanktonPulseGrenade::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    if (m_iTracksTarget != 0) {
        m_fScale += a_fDeltaTime;
        if (m_fScale > 1.0f)
            m_fScale = 1.0f;
        if (m_pPulse)
            SetScale(((AAnimatableObject *)m_pPulse)->GetModelRef()->m_vScale, m_fScale);

        TMatrix44 oMatrix;
        m_pFollowedAnimatable->GetModelRef()->GetBoneMatrix(m_iBone, oMatrix);
        m_vPosition = oMatrix.GetTranslation();
        ResetLifeTime();
    } else {
        m_fSpinTime += a_fDeltaTime;
        if (m_pPulse) {
            TFLOAT fScale = cosf(m_fSpinTime * g_fTwoPi * 3.0f);
            SetScale(((AAnimatableObject *)m_pPulse)->GetModelRef()->m_vScale, fScale * 0.25f + 1.0f);
        }

        m_vVelocity.y += a_fDeltaTime * 13.0f;
        TVector4 vStart = m_vPosition;
        TVector4 vDirection = m_vVelocity;
        vDirection.Normalise();
        AProjectile::Update(a_fDeltaTime);

        if (m_pEffect)
            m_pEffect->m_vPosition = m_vPosition;

        TFLOAT fDistance = TVector4::Distance(vStart, m_vPosition);
        TINT iMask = -0x294;
        ACollisionHitList oHits;

        ACollisionHitView *pResult = (ACollisionHitView *)ACollisionManager2::ms_pSingleton->CollideRay(
            vStart, vDirection, fDistance, &oHits, m_pShooter->m_pCollision, TNULL, 0, iMask, g_uiProjectileHitMask);
        if (pResult) {
            TVector4 vSound = vStart + vDirection * fDistance;
            ASoundManager::ms_pSingleton->PlayCue3D(0x10A, *(const TVector3 *)&vSound, -1.0f);

            if (pResult->m_pObject->IsA(&ANTCharEntity::ms_oClass)) {
                TObject &rObject = *pResult->m_pObject;
                ANTCharEntity &rEntity = static_cast<ANTCharEntity &>(rObject);
                if (rEntity.GetPhasedOut() == TNULL)
                    rEntity.HandleMessage(m_pShooter ? static_cast<TObject *>(m_pShooter) : TNULL, 0x56, &vSound);
            } else if (pResult->m_pObject->IsA(&AShield::ms_oClass)) {
                TObject &rObject = *pResult->m_pObject;
                ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
                rEntity.HandleMessage(m_pShooter ? static_cast<TObject *>(m_pShooter) : TNULL, 0x56, &vSound);
            }

            AParticleManager::ms_pSingleton->StartEffect(g_strPlanktonExplosionSparks, vSound, TVector4::VEC_NEGY, TTRUE);

            ACollisionHitListIterator oIt(0, (ACollisionHitList *)TNULL);
            oIt = oHits.Begin();
            while (oIt != oHits.End()) {
                ACollisionHitRecord &rHit = oIt.m_pHits->m_aHits[oIt.m_iIndex];
                ANTWorldEntity *pEntity = (ANTWorldEntity *)rHit.m_iEntity;
                if (pEntity == TNULL || pEntity->IsA(&APropPlatform::ms_oClass)) {
                    AShockwaveManager::ms_pSingleton->StartShockwave((ANTCharEntity *)m_pShooter, 0x56, &vSound, 2, 2.0f,
                                              g_pBossData->m_pEffects->m_fGrenadeShockwave1,
                                              g_pBossData->m_pEffects->m_fGrenadeShockwave2,
                                              g_pBossData->m_pEffects->m_fGrenadeShockwave3);
                    AParticleManager::ms_pSingleton->StartEffect(g_strPlanktonBallImpact, vSound, TVector4::VEC_NEGY, TTRUE);
                    break;
                }
                ++oIt;
            }
            Finish();
            return;
        }
    }

    if (m_pPulse)
        ((AAnimatableObject *)m_pPulse)->GetModelRef()->SetPosition(m_vPosition);
    if (HasParticle(m_oShadow) == TTRUE)
        m_oShadow.UpdateBelowOwner();
}

void AProjectilePlanktonPulseGrenade::UpdateBillboards()
{
    if (m_pPulse) {
        TRef<AModelInstance> oRef(((AAnimatableObject *)m_pPulse)->GetModelRef());
        oRef->UpdateBillboard();
    }
}

void AProjectilePlanktonPulseGrenade::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pPulse->GetNamedRef();
    m_pPulseAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pPulseAnimation->Create(&g_strAnimLoop, ((AAnimatableObject *)m_pPulse)->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pPulseAnimation);
}

void AProjectilePlanktonPulseGrenade::SetUp(TINT a_iUnk1, TINT a_iUnk2)
{
    m_iBone = a_iUnk1;
    m_iTracksTarget = 1;
    m_pFollowedAnimatable = (AAnimatableObject *)a_iUnk2;
    if (a_iUnk2 == 0)
        m_pFollowedAnimatable = (AAnimatableObject *)m_pShooter->m_iAnimatable;
}

TFLOAT AProjectilePlanktonPulseGrenade::StrippedNegOne() { return -1.0f; }



