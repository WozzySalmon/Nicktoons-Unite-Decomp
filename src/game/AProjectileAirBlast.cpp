// Unit 0x7F1771B4-0x7F17845C (was game/Unk7F1771B4.cpp): AProjectileAirBlast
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
extern TPString8 lbl_801970C4;

extern TPString8 lbl_80196E60;

extern TPString8 lbl_80196E30;

extern TPString8 lbl_80196E34;

extern T2GlobalAllocator lbl_80197624;

extern TINT lbl_80198068 __asm__("lbl_80198068");

extern AAnimatableObjectManagerView *s_pUnk __asm__("_t10TSingleton1Z24AAnimatableObjectManager.ms_pSingleton");

TDEFINE_CLASS(AProjectileAirBlast, AProjectile, 0x10000, 16);

AProjectileAirBlast::AProjectileAirBlast()
    : AProjectile(8)
{
    AAnimatableObjectManagerView *pUnk = s_pUnk;
    m_iUnk48 = 0;
    m_fUnk54 = -1.0f;
    void *pFound = pUnk->FindType(&lbl_801970C4);
    if (pFound == TNULL) {
        m_pUnk40 = (AAnimatableObject *)pUnk->CreateObjectFromModel("jimmy_wpncone", 0, 0);
    } else {
        m_pUnk40 = (AAnimatableObject *)pUnk->CreateObjectFromType(pFound, 0, 0);
    }

    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 6.5f));
    }
    m_pUnk40->SetVisible(0);
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->SetBlendModeByClass();
    }
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->SetFXMaterialFlag(0);
    }
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        AModelInstance *pModel = oModel;
        TString8 strBone("clocator");
        m_iUnk50 = pModel->GetBone(strBone);
    }
    CreateAnimations();
}

AProjectileAirBlast::~AProjectileAirBlast()
{
    if (m_pUnk40) {
        {
            TRef<ANamedAnimationSet> oSet;
            oSet = m_pUnk40->m_oUnk18.m_pNamedAnimationSet;
            oSet->RemoveAnimation(m_pUnk44);
        }
        s_pUnk->DestroyObject(m_pUnk40);
    }
    if (m_pUnk44)
        delete m_pUnk44;
}

void AProjectileAirBlast::Start(ANTWorldEntity *a_pEntity, TINT a_iUnk2, const TMatrix44 &a_rcTransform)
{
    m_pUnk4C = a_pEntity;
    m_iUnk48 = a_iUnk2;
    m_vUnk10 = a_rcTransform.GetTranslation();

    m_pUnk40->GetModelRef()->SetMatrix(a_rcTransform);
    m_pUnk40->GetModelRef()->SetOpacity(1.0f);
    m_pUnk40->SetVisible(1);

    TFLOAT fTime = m_pUnk40->PlayAnimation(lbl_80196E60)->GetDuration();
    m_fUnk54 = m_fUnk58 = fTime;
    if (m_iUnk48 != 0) {
        m_fUnk5C = AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk34;
        TVector4 vDirection = a_rcTransform.AsBasisVector4(BASISVECTOR_FORWARD) *
                              -AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk38;
        m_vUnk20 = vDirection;
    } else {
        m_fUnk5C = 1.0f;
    }

    m_pUnk40->GetModelRef()->SetUnk20(TVector4(m_fUnk5C, m_fUnk5C, m_fUnk5C, 1.0f));

    TMatrix44 oMatrix;
    m_pUnk40->GetModelRef()->GetBoneMatrix(m_iUnk50, oMatrix);
    // Computed and dropped, as in the original (the offset of the cone's
    // bone from the launch point, y and z swapped).
    TVector4 vOffset = oMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    const TVector4 &rcPosition = m_vUnk10;
    vOffset -= rcPosition;
    TFLOAT fY = vOffset.y;
    vOffset.y = vOffset.z;
    vOffset.z = -fY;
}

void AProjectileAirBlast::Update(TFLOAT a_fDeltaTime)
{
    AProjectile::Update(a_fDeltaTime);

    if (m_iUnk48 != 0) {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->SetPosition(m_vUnk10);
    }
    m_pUnk40->Update(a_fDeltaTime);

    if (m_pUnk40->m_oUnk18.GetMainAnimation() == 0) {
        Finish();
        return;
    }

    TFLOAT fRemaining = m_fUnk58 - (m_iUnk48 != 0 ? AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk30
                                                  : AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk2C);
    TFLOAT fOld = m_fUnk54;
    m_fUnk54 -= a_fDeltaTime;
    // The blast fires once, in the frame its timer passes fRemaining.
    if (fRemaining < fOld && fRemaining >= m_fUnk54) {
        TMatrix44 oMatrix;
        m_pUnk40->GetModelRef()->GetBoneMatrix(m_iUnk50, oMatrix);
        TVector4 vDirection = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        vDirection.Negate3(vDirection);
        TVector4 vStart = oMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        if (m_iUnk48 != 0)
            AParticleManager::ms_pSingleton->StartEffect(lbl_80196E34, vStart, vDirection, TTRUE);
        else
            AParticleManager::ms_pSingleton->StartEffect(lbl_80196E30, vStart, vDirection, TTRUE);
    }

    TFLOAT fDuration = m_fUnk58 - AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk28;
    if (fDuration >= m_fUnk54) {
        TFLOAT fRatio = m_fUnk54 / fDuration;
        m_pUnk40->GetModelRef()->SetOpacity(fRatio);
    }

    TUINT8 aUnk10[0x10];
    TFLOAT fRadius = m_fUnk5C * 0.279f;
    // The trace writes the hit distance through fDist.
    TFLOAT fDist = -1.0f;

    TVector4 vDirection;
    m_pUnk40->GetModelRef()->GetUpAxis(vDirection);
    vDirection.Negate3(vDirection);

    TMatrix44 oMatrix;
    m_pUnk40->GetModelRef()->GetBoneMatrix(m_iUnk50, oMatrix);
    TVector4 vPos = oMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    vPos.w = fRadius;

    ACollisionObject *pEntity = ACollisionManager2::ms_pSingleton->CollideSphere(
        &vPos, &fDist, aUnk10, m_pUnk4C->m_pCollision, TNULL, 0x20, 0xC1, lbl_80198068);
    if (pEntity) {
        if ((TUINT)(pEntity->m_iOwnerKind - 1) <= 1U) {
            TVector4 vSum = vPos + vDirection * fDist;
            // The original writes 1 to the trace start's w here (nothing
            // reads it afterwards); vSum keeps the radius as its w.
            vPos.w = 1.0f;
            TObject &oObject = *pEntity->m_pOwner;
            ANTWorldEntity *pTarget = &static_cast<ANTWorldEntity &>(oObject);
            pTarget->HandleMessage(static_cast<TObject *>(this), m_iUnk48 != 0 ? 2 : 1, &vSum);
        }
    }
}

void AProjectileAirBlast::Finish()
{
    m_pUnk40->SetVisible(0);
    AProjectile::Finish();
}

void AProjectileAirBlast::OnLifeTimeEnd()
{
    m_pUnk40->KillAllAnimations();
    Finish();
}

void AProjectileAirBlast::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pUnk40->m_oUnk18.GetNamedAnimationSet();

    m_pUnk44 = new ANamedAnimation(&lbl_80197624);

    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 0;
    m_pUnk44->Create(&lbl_80196E60, m_pUnk40->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pUnk44);
}

// Stand-in for a stripped function: its -1.0f sits after the last function's
// constants, before the vtable.
static TSTRIPPED void AProjectileAirBlast_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
