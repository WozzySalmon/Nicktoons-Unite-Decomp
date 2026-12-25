// Unit 0x7F13F35C-0x7F1401C0 (will be game/APropDoor.cpp): APropDoor
// (include/game/APropDoor.h).

#include <new>
// These unused inline functions write the strings the original has after
// "bad_alloc" (the same ones AActorBoxGhost's unit has).
#include "toshi/TTextureFactory.h"
#include "game/APropDoor.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AEntityParams.h"
#include "game/AToshiAnimationRef.h"
#include "game/TModelSceneObjectView.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TStringManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRef.h"

// The pooled animation names, filled in by TPString8Initialiser.
extern TPString8 g_strAnimClose;
extern TPString8 g_strAnimOpen;
extern T2GlobalAllocator g_oGlobalAllocator;


TDEFINE_CLASS_NORUNTIME(APropDoor, AWorldPropAnimated, 0x10000, 1);

APropDoor::APropDoor()
{
    m_iOpened = 1;
    m_iDoorState = 3;
    m_iClosing = 0;
    m_bStayOpen = TFALSE;
    m_pOpenAnimation = TNULL;
    m_iUnk178 = 1;
    m_fCloseTime = 0.0f;
    m_pCloseAnimation = TNULL;
    m_pPlaying = TNULL;
    m_ucEntityBits |= 0x80;
}

APropDoor::~APropDoor()
{
    if (m_pAnimatable) {
        if (m_pOpenAnimation) {
            TRef<ANamedAnimationSet> oSet;
            oSet = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oSet->RemoveAnimation(m_pOpenAnimation);
        }
        if (m_pOpenAnimation)
            delete m_pOpenAnimation;
        if (m_pCloseAnimation) {
            TRef<ANamedAnimationSet> oSet;
            oSet = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oSet->RemoveAnimation(m_pCloseAnimation);
        }
        if (m_pCloseAnimation)
            delete m_pCloseAnimation;
    }
}

void APropDoor::SetMatrix(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::SetMatrix(a_rcTransform);

    const TVector4 &rcPosition = m_vTranslation;
    TVector4 oPosition = rcPosition + TVector4::VEC_NEGY * GetHalfSize()->y;
    m_pCollision->m_vCentre = oPosition;
}

void APropDoor::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::SetPosition(a_rcPosition);

    const TVector4 &rcPosition = m_vTranslation;
    TVector4 oPosition = rcPosition + TVector4::VEC_NEGY * GetHalfSize()->y;
    m_pCollision->m_vCentre = oPosition;
}

void APropDoor::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    {
        TRef<AModelInstance> oRef(m_pAnimatable->GetModelRef());
        oRef->SetMatrix(GetTransform());
    }

    if (m_iDoorState == 0) {
        if (m_pAnimatable->IsAnimationDone(g_strAnimOpen) == 1) {
            m_iDoorState = 1;
            m_pPlaying = TNULL;
        }
    }
    if (m_iDoorState == 2 && m_pAnimatable->IsAnimationDone(g_strAnimClose) == 1) {
        m_iDoorState = 3;
        m_pPlaying = TNULL;
    }
    if (m_iClosing != 0) {
        m_fCloseTime -= a_fDeltaTime;
        if (m_fCloseTime <= 0.0f) {
            m_iClosing = 0;
            m_pPlaying->SetSpeed(1.0f);
        }
    }
}

// Stands for a member the original linker stripped: its 0.0f constant
// follows the per-frame update's two in this unit's .rodata.
TSTRIPPED TFLOAT APropDoor::UnkStripped1() { return 0.0f; }

void APropDoor::Open()
{
    if (m_bStayOpen == 0) {
        if (m_iDoorState == 1) {
            m_iDoorState = 2;
            m_pPlaying = (AToshiAnimationRef *)m_pAnimatable->PlayAnimation(g_strAnimClose);
        } else if (m_iDoorState == 0) {
            m_iDoorState = 2;
            PlayDoorAnimation(g_strAnimClose);
        }
    }
}

void APropDoor::Close()
{
    if (m_iDoorState == 3) {
        m_iDoorState = 0;
        m_pPlaying = (AToshiAnimationRef *)m_pAnimatable->PlayAnimation(g_strAnimOpen);
    } else if (m_iDoorState == 2) {
        m_iDoorState = 0;
        PlayDoorAnimation(g_strAnimOpen);
    }
}

void APropDoor::CloseAtOnce()
{
    Close();
    FinishDoorAnimation();
}

void APropDoor::PlayDoorAnimation(const TPString8 &a_rName)
{
    AAnimatableObject *pObject = m_pAnimatable;
    AToshiAnimationRef *pAnimation = pObject->m_oAnimations.GetMainAnimation();
    TFLOAT fSpeed;
    if (pAnimation == TNULL) {
        fSpeed = 0.0f;
    } else {
        TFLOAT fDuration = pAnimation->GetDuration();
        TFLOAT fTime = pAnimation->GetTime();
        fSpeed = fDuration - fTime;
        TFLOAT fDuration2 = pAnimation->GetDuration();
        TFLOAT fAnimLength = pObject->GetAnimationDuration(a_rName);
        fSpeed = (fSpeed / fDuration2) * fAnimLength;
    }

    pObject->KillAllAnimations();
    m_pPlaying = (AToshiAnimationRef *)m_pAnimatable->PlayAnimation(a_rName);
    m_pPlaying->SetTime(fSpeed);
    m_pPlaying->SetWeight(1.0f);
}

void APropDoor::FinishDoorAnimation()
{
    AToshiAnimationRef *pAnimation = m_pAnimatable->m_oAnimations.GetMainAnimation();
    TFLOAT fTime;
    if (pAnimation == TNULL)
        fTime = 0.0f;
    else
        fTime = pAnimation->GetDuration();
    m_pPlaying->SetTime(fTime);
    m_pPlaying->SetWeight(1.0f);
}

void APropDoor::SetHalfSize(const TVector4 &a_rcColour)
{
    if (m_pCollision)
        m_pCollision->m_vHalfSize = a_rcColour;
    AWorldPropAnimated::SetHalfSize(a_rcColour);
    m_fEntityRadius = a_rcColour.Magnitude();
}

void APropDoor::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    TINT iGarageDoor;
    TVector4 oDimensions;
    {
        TRef<AModelInstance> oRef;
        oRef = m_pAnimatable->GetModelInstance();
        iGarageDoor = TStringManager::String8CompareNoCase(*oRef->GetModelName(), "dp_l2_garagedoor");
    }

    if (iGarageDoor == 0) {
        oDimensions = TVector4(3.5f, 2.0f, 3.0f, 1.0f);
    } else {
        a_pProperties->GetValue(oDimensions, "AABBDimensions");
    }
    SetHalfSize(oDimensions);
    a_pProperties->GetIntAsBool(m_bStayOpen, "StayOpen");
    CreateAnimations();

    TModel *pModel;
    {
        TRef<AModelInstance> oRef(m_pAnimatable->GetModelRef());
        pModel = oRef->m_pSceneObject->m_pModelInstance->m_pModel;
    }
    // Doubles the radius the model is culled with.
    TModelLOD &rLOD = pModel->m_LODs[0];
    rLOD.m_BoundingSphere.m_fRadius *= 2.0f;
    pModel->m_fUnk0C *= 2.0f;
}

// Another stripped member: its -1.0f follows slot 34's constants.
TSTRIPPED TFLOAT APropDoor::UnkStripped2() { return -1.0f; }

void APropDoor::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pOpenAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    m_pCloseAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;

    if (m_pOpenAnimation->Create(&g_strAnimOpen, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1)
        pSet->AddAnimation(m_pOpenAnimation);
    if (m_pCloseAnimation->Create(&g_strAnimClose, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1)
        pSet->AddAnimation(m_pCloseAnimation);
}
