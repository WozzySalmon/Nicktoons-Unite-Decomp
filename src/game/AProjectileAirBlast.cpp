// Unit 0x7F1771B4-0x7F17845C (was game/AProjectileAirBlast.cpp): AProjectileAirBlast
// (include/game/AProjectileAirBlast.h).
#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's strings and floats.
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACollisionManager2.h"
#include "game/AGameplayData.h"
#include "game/AProjectileAirBlast.h"

// Pooled names filled in by a TPString8Initialiser table.
extern TPString8 g_strJimmyWpncone;

extern TPString8 g_strAnimLoop;

extern TPString8 g_strAirPuffMoving;

extern TPString8 g_strAirPuffMovingBig;

extern T2GlobalAllocator g_oGlobalAllocator;

extern TINT g_uiProjectileHitMask __asm__("g_uiProjectileHitMask");

extern AAnimatableObjectManagerView *s_pUnk __asm__("_t10TSingleton1Z24AAnimatableObjectManager.ms_pSingleton");

TDEFINE_CLASS(AProjectileAirBlast, AProjectile, 0x10000, 16);

AProjectileAirBlast::AProjectileAirBlast()
    : AProjectile(8)
{
    AAnimatableObjectManagerView *pUnk = s_pUnk;
    m_iFollowsTarget = 0;
    m_fTimeLeft = -1.0f;
    void *pFound = pUnk->FindType(&g_strJimmyWpncone);
    if (pFound == TNULL) {
        m_pAnimatable = (AAnimatableObject *)pUnk->CreateObjectFromModel("jimmy_wpncone", 0, 0);
    } else {
        m_pAnimatable = (AAnimatableObject *)pUnk->CreateObjectFromType(pFound, 0, 0);
    }

    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 6.5f));
    }
    m_pAnimatable->SetVisible(0);
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->SetBlendModeByClass();
    }
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->SetFXMaterialFlag(0);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        AModelInstance *pModel = oModel;
        TString8 strBone("clocator");
        m_iMuzzleBone = pModel->GetBone(strBone);
    }
    CreateAnimations();
}

AProjectileAirBlast::~AProjectileAirBlast()
{
    if (m_pAnimatable) {
        {
            TRef<ANamedAnimationSet> oSet;
            oSet = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oSet->RemoveAnimation(m_pAnimation);
        }
        s_pUnk->DestroyObject(m_pAnimatable);
    }
    if (m_pAnimation)
        delete m_pAnimation;
}

void AProjectileAirBlast::Start(ANTWorldEntity *a_pEntity, TINT a_iUnk2, const TMatrix44 &a_rcTransform)
{
    m_pHolder = a_pEntity;
    m_iFollowsTarget = a_iUnk2;
    m_vPosition = a_rcTransform.GetTranslation();

    m_pAnimatable->GetModelRef()->SetMatrix(a_rcTransform);
    m_pAnimatable->GetModelRef()->SetOpacity(1.0f);
    m_pAnimatable->SetVisible(1);

    TFLOAT fTime = m_pAnimatable->PlayAnimation(g_strAnimLoop)->GetDuration();
    m_fTimeLeft = m_fDuration = fTime;
    if (m_iFollowsTarget != 0) {
        m_fConeScale = AGameplayData::ms_pSingleton->m_pEffects->m_fAirBlastConeScale;
        TVector4 vDirection = a_rcTransform.AsBasisVector4(BASISVECTOR_FORWARD) *
                              -AGameplayData::ms_pSingleton->m_pEffects->m_fAirBlastConeOffset;
        m_vVelocity = vDirection;
    } else {
        m_fConeScale = 1.0f;
    }

    m_pAnimatable->GetModelRef()->SetScale(TVector4(m_fConeScale, m_fConeScale, m_fConeScale, 1.0f));

    TMatrix44 oMatrix;
    m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iMuzzleBone, oMatrix);
    // Computed and dropped, as in the original (the offset of the cone's
    // bone from the launch point, y and z swapped).
    TVector4 vOffset = oMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    const TVector4 &rcPosition = m_vPosition;
    vOffset -= rcPosition;
    TFLOAT fY = vOffset.y;
    vOffset.y = vOffset.z;
    vOffset.z = -fY;
}

void AProjectileAirBlast::Update(TFLOAT a_fDeltaTime)
{
    AProjectile::Update(a_fDeltaTime);

    if (m_iFollowsTarget != 0) {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->SetPosition(m_vPosition);
    }
    m_pAnimatable->Update(a_fDeltaTime);

    if (m_pAnimatable->m_oAnimations.GetMainAnimation() == 0) {
        Finish();
        return;
    }

    TFLOAT fRemaining = m_fDuration - (m_iFollowsTarget != 0 ? AGameplayData::ms_pSingleton->m_pEffects->m_fAirBlastTime3
                                                  : AGameplayData::ms_pSingleton->m_pEffects->m_fAirBlastTime2);
    TFLOAT fOld = m_fTimeLeft;
    m_fTimeLeft -= a_fDeltaTime;
    // The blast fires once, in the frame its timer passes fRemaining.
    if (fRemaining < fOld && fRemaining >= m_fTimeLeft) {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iMuzzleBone, oMatrix);
        TVector4 vDirection = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        vDirection.Negate3(vDirection);
        TVector4 vStart = oMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        if (m_iFollowsTarget != 0)
            AParticleManager::ms_pSingleton->StartEffect(g_strAirPuffMovingBig, vStart, vDirection, TTRUE);
        else
            AParticleManager::ms_pSingleton->StartEffect(g_strAirPuffMoving, vStart, vDirection, TTRUE);
    }

    TFLOAT fDuration = m_fDuration - AGameplayData::ms_pSingleton->m_pEffects->m_fAirBlastTime1;
    if (fDuration >= m_fTimeLeft) {
        TFLOAT fRatio = m_fTimeLeft / fDuration;
        m_pAnimatable->GetModelRef()->SetOpacity(fRatio);
    }

    TUINT8 aUnk10[0x10];
    TFLOAT fRadius = m_fConeScale * 0.279f;
    // The trace writes the hit distance through fDist.
    TFLOAT fDist = -1.0f;

    TVector4 vDirection;
    m_pAnimatable->GetModelRef()->GetUpAxis(vDirection);
    vDirection.Negate3(vDirection);

    TMatrix44 oMatrix;
    m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iMuzzleBone, oMatrix);
    TVector4 vPos = oMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    vPos.w = fRadius;

    ACollisionObject *pEntity = ACollisionManager2::ms_pSingleton->CollideSphere(
        &vPos, &fDist, aUnk10, m_pHolder->m_pCollision, TNULL, 0x20, 0xC1, g_uiProjectileHitMask);
    if (pEntity) {
        if ((TUINT)(pEntity->m_iOwnerKind - 1) <= 1U) {
            TVector4 vSum = vPos + vDirection * fDist;
            // The original writes 1 to the trace start's w here (nothing
            // reads it afterwards); vSum keeps the radius as its w.
            vPos.w = 1.0f;
            TObject &oObject = *pEntity->m_pOwner;
            ANTWorldEntity *pTarget = &static_cast<ANTWorldEntity &>(oObject);
            pTarget->HandleMessage(static_cast<TObject *>(this), m_iFollowsTarget != 0 ? 2 : 1, &vSum);
        }
    }
}

void AProjectileAirBlast::Finish()
{
    m_pAnimatable->SetVisible(0);
    AProjectile::Finish();
}

void AProjectileAirBlast::OnLifeTimeEnd()
{
    m_pAnimatable->KillAllAnimations();
    Finish();
}

void AProjectileAirBlast::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 0;
    m_pAnimation->Create(&g_strAnimLoop, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pAnimation);
}

// Stand-in for a stripped function: its -1.0f sits after the last function's
// constants, before the vtable.
static TSTRIPPED void AProjectileAirBlast_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
