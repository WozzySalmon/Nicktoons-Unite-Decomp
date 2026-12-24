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
#include "game/TUnk7F021524.h"
#include "game/TUnk7F177094.h"
#include "game/ACollisionManager2.h"
#include "game/ABossData.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/APropPlatform.h"
#include "game/AShield.h"
#include "game/ACollisionHitView.h"
#include "game/AProjectilePlanktonPulseGrenade.h"

extern TPString8 lbl_80196E60 __asm__("lbl_80196E60");
extern TPString8 lbl_80197018 __asm__("lbl_80197018");
extern TPString8 lbl_80197178 __asm__("lbl_80197178");
extern TPString8 lbl_8019717C __asm__("lbl_8019717C");
extern TPString8 lbl_80197180 __asm__("lbl_80197180");
extern AAnimatableObjectManagerView *lbl_80195678 __asm__("_t10TSingleton1Z24AAnimatableObjectManager.ms_pSingleton");
extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");
extern TINT lbl_80198068 __asm__("lbl_80198068");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

TDEFINE_CLASS(AProjectilePlanktonPulseGrenade, AProjectile, 0x10000, 16);

AProjectilePlanktonPulseGrenade::AProjectilePlanktonPulseGrenade()
    : AProjectile(0x1F),
      m_pShooter(TNULL),
      m_pUnk44(TNULL),
      m_pFollowedAnimatable(TNULL),
      m_pUnk4C(TNULL),
      m_iTracksTarget(0),
      m_iUnk54(-1),
      m_fUnk58(-1.0f),
      m_pUnk5C(TNULL),
      m_oUnk60(this, 0xF48723FF, 3.0f),
      m_fUnk70(0.0f)
{
}

AProjectilePlanktonPulseGrenade::~AProjectilePlanktonPulseGrenade() {}

void AProjectilePlanktonPulseGrenade::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    ResetLifeTime();
    AAnimatableObjectManagerView *pTable = lbl_80195678;
    void *pFound = pTable->FindType(&lbl_80197018);
    if (pFound == TNULL)
        m_pUnk44 = (TUnk7F021524 *)pTable->CreateObjectFromModel("fx_laserpulseeye", 0, 0);
    else
        m_pUnk44 = (TUnk7F021524 *)pTable->CreateObjectFromType(pFound, 0, 0);

    if (m_pUnk44) {
        CreateAnimations();
        ((AAnimatableObject *)m_pUnk44)->PlayAnimation(lbl_80196E60);
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            oRef->SetFXBlendMode2();
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            oRef->m_iFlags |= 0x10;
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            oRef->SetFXMaterialFlag(1);
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            oRef->SetPosition(a_rUnk10);
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            AModelInstance *pModel = oRef;
            TVector4 *pVec = &pModel->m_vScale;
            pVec->x = 0.25f;
            pVec->y = 0.25f;
            pVec->z = 0.25f;
            pVec->w = 1.0f;
        }
        ((AAnimatableObject *)m_pUnk44)->SetVisible(1);
    }

    m_fUnk58 = 0.25f;
    m_fUnk70 = 0.0f;
    m_oUnk60.Start();
}

void AProjectilePlanktonPulseGrenade::Launch(const TVector4 &a_rUnk20)
{
    m_vUnk20 = a_rUnk20;
    m_iTracksTarget = 0;
    if (m_pUnk44) {
        TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
        AModelInstance *pModel = oRef;
        TVector4 *pVec = &pModel->m_vScale;
        pVec->x = 1.0f;
        pVec->y = 1.0f;
        pVec->z = 1.0f;
        pVec->w = 1.0f;
    }
    m_pUnk5C = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        lbl_8019717C, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
}

void AProjectilePlanktonPulseGrenade::Finish()
{
    if (m_iUnk30 == 0)
        return;

    m_oUnk60.Stop();
    if (m_pUnk44) {
        {
            TRef<ANamedAnimationSet> oSet(m_pUnk44->m_oRef28);
            oSet->RemoveAnimation(m_pUnk4C);
        }
        if (m_pUnk4C)
            delete m_pUnk4C;
        m_pUnk4C = TNULL;
        ((AAnimatableObject *)m_pUnk44)->SetVisible(0);
        lbl_80195678->DestroyObject(m_pUnk44);
        m_pUnk44 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->StopEmitting(0, 1);
        m_pUnk5C = TNULL;
    }
    AProjectile::Finish();
    m_pShooter = TNULL;
    m_pFollowedAnimatable = TNULL;
    m_iUnk54 = -1;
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
    if (m_iUnk30 == 0)
        return;

    if (m_iTracksTarget != 0) {
        m_fUnk58 += a_fDeltaTime;
        if (m_fUnk58 > 1.0f)
            m_fUnk58 = 1.0f;
        if (m_pUnk44)
            SetScale(((AAnimatableObject *)m_pUnk44)->GetModelRef()->m_vScale, m_fUnk58);

        TMatrix44 oMatrix;
        m_pFollowedAnimatable->GetModelRef()->GetBoneMatrix(m_iUnk54, oMatrix);
        m_vUnk10 = oMatrix.GetTranslation();
        ResetLifeTime();
    } else {
        m_fUnk70 += a_fDeltaTime;
        if (m_pUnk44) {
            TFLOAT fScale = Unk7F312390(m_fUnk70 * lbl_801984D0 * 3.0f);
            SetScale(((AAnimatableObject *)m_pUnk44)->GetModelRef()->m_vScale, fScale * 0.25f + 1.0f);
        }

        m_vUnk20.y += a_fDeltaTime * 13.0f;
        TVector4 vStart = m_vUnk10;
        TVector4 vDirection = m_vUnk20;
        vDirection.Normalise();
        AProjectile::Update(a_fDeltaTime);

        if (m_pUnk5C)
            m_pUnk5C->m_vPosition = m_vUnk10;

        TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);
        TINT iMask = -0x294;
        ACollisionHitList oHits;

        ACollisionHitView *pResult = (ACollisionHitView *)ACollisionManager2::ms_pSingleton->CollideRay(
            vStart, vDirection, fDistance, &oHits, m_pShooter->m_pCollision, TNULL, 0, iMask, lbl_80198068);
        if (pResult) {
            TVector4 vSound = vStart + vDirection * fDistance;
            ASoundManager::ms_pSingleton->PlayCue3D(0x10A, *(const TVector3 *)&vSound, -1.0f);

            if (pResult->m_pUnk34->IsA(&ANTCharEntity::ms_oClass)) {
                TObject &rObject = *pResult->m_pUnk34;
                ANTCharEntity &rEntity = static_cast<ANTCharEntity &>(rObject);
                if (rEntity.GetPhasedOut() == TNULL)
                    rEntity.HandleMessage(m_pShooter ? static_cast<TObject *>(m_pShooter) : TNULL, 0x56, &vSound);
            } else if (pResult->m_pUnk34->IsA(&AShield::ms_oClass)) {
                TObject &rObject = *pResult->m_pUnk34;
                ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
                rEntity.HandleMessage(m_pShooter ? static_cast<TObject *>(m_pShooter) : TNULL, 0x56, &vSound);
            }

            AParticleManager::ms_pSingleton->StartEffect(lbl_80197180, vSound, TVector4::VEC_NEGY, TTRUE);

            ACollisionHitListIterator oIt(0, (ACollisionHitList *)TNULL);
            oIt = oHits.Begin();
            while (oIt != oHits.End()) {
                ACollisionHitRecord &rHit = oIt.m_pHits->m_aHits[oIt.m_iIndex];
                ANTWorldEntity *pEntity = (ANTWorldEntity *)rHit.m_iUnk10;
                if (pEntity == TNULL || pEntity->IsA(&APropPlatform::ms_oClass)) {
                    AShockwaveManager::ms_pSingleton->StartShockwave((ANTCharEntity *)m_pShooter, 0x56, &vSound, 2, 2.0f,
                                              g_pUnk80195B1C->m_pUnk10->m_fUnk64,
                                              g_pUnk80195B1C->m_pUnk10->m_fUnk68,
                                              g_pUnk80195B1C->m_pUnk10->m_fUnk6C);
                    AParticleManager::ms_pSingleton->StartEffect(lbl_80197178, vSound, TVector4::VEC_NEGY, TTRUE);
                    break;
                }
                ++oIt;
            }
            Finish();
            return;
        }
    }

    if (m_pUnk44)
        ((AAnimatableObject *)m_pUnk44)->GetModelRef()->SetPosition(m_vUnk10);
    if (HasParticle(m_oUnk60) == TTRUE)
        m_oUnk60.UpdateBelowOwner();
}

void AProjectilePlanktonPulseGrenade::UpdateBillboards()
{
    if (m_pUnk44) {
        TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
        oRef->UpdateBillboard();
    }
}

void AProjectilePlanktonPulseGrenade::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pUnk44->GetNamedRef();
    m_pUnk4C = new ANamedAnimation(&lbl_80197624);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pUnk4C->Create(&lbl_80196E60, ((AAnimatableObject *)m_pUnk44)->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pUnk4C);
}

void AProjectilePlanktonPulseGrenade::SetUp(TINT a_iUnk1, TINT a_iUnk2)
{
    m_iUnk54 = a_iUnk1;
    m_iTracksTarget = 1;
    m_pFollowedAnimatable = (AAnimatableObject *)a_iUnk2;
    if (a_iUnk2 == 0)
        m_pFollowedAnimatable = (AAnimatableObject *)m_pShooter->m_iUnkD0;
}

TFLOAT AProjectilePlanktonPulseGrenade::StrippedNegOne() { return -1.0f; }



