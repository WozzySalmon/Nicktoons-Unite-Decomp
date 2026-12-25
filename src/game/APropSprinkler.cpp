// Unit 0x7F137CA0-0x7F138780: APropSprinkler (include/game/APropSprinkler.h).

#include <new>
#include "game/APropSprinkler.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ATimmyWeapon.h"
#include "toshi/TModelSceneObject.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AEntityParams.h"
#include "game/AToshiAnimationInterface.h"

TDEFINE_CLASS(APropSprinkler, AWorldPropAnimated, 0x10000, 16);

APropSprinkler::APropSprinkler()
    : AWorldPropAnimated(g_strSprinkler)
{
    ACollisionModelSet *pSet;
    ACollisionModelInstance *pList;
    m_iSpraying = 1;
    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), 0);

    pSet = m_pAnimatable->GetModelRef()->m_pModel->m_pCollision;
    pList = TNULL;
    if (pSet) {
        pList = new ACollisionModelInstance();
        pList->Create(pSet, m_pAnimatable->GetModelRef()->m_pSceneObject);
        m_pCollision->m_pList = pList;
    }

    SetVisible(1);
    ResetComponents();
    m_oListener.Connect(&m_pAnimatable->m_oEventEmitter, this, AnimationEventCallback, 0);
    m_pWeapon = new AWeaponWaterSpray();
    m_pWeapon->SetModel(m_pAnimatable->GetModelRef(), -1);
}

APropSprinkler::~APropSprinkler()
{
    delete m_pWeapon;
    m_oListener.Disconnect();
}

void APropSprinkler::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TVector4 *pPos = &m_vTranslation;
    AWorldPropAnimated::SetMatrix(a_rcTransform);

    TVector4 vPos = *pPos + TVector4::VEC_NEGY * GetHalfSize()->y;
    m_pCollision->m_vCentre = vPos;
}

void APropSprinkler::SetPosition(const TVector4 &a_rcPosition)
{
    const TVector4 *pPos = &a_rcPosition;
    AWorldPropAnimated::SetPosition(a_rcPosition);

    TVector4 vPos = *pPos + TVector4::VEC_NEGY * GetHalfSize()->y;
    m_pCollision->m_vCentre = vPos;
}

void APropSprinkler::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);
    m_pWeapon->Update(a_fDeltaTime);
}

void APropSprinkler::SetHalfSize(const TVector4 &a_rcColour)
{
    m_pCollision->m_vHalfSize = a_rcColour;
    AWorldPropAnimated::SetHalfSize(a_rcColour);
    m_fEntityRadius = a_rcColour.Magnitude();
}

void APropSprinkler::ProcessParams(AEntityParams *a_pProperties)
{
    TVector4 oVec;

    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);

    a_pProperties->GetValue(oVec, "AABBDimensions");
    TVector4 *pVec = &oVec;
    pVec->Multiply(0.5f);
    SetHalfSize(*pVec);
}

TBOOL AnimationEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return static_cast<APropSprinkler *>(a_pCaller)->HandleAnimationEvents(static_cast<AAnimatableObject *>(a_pOwner), static_cast<AAnimationEventList *>(a_pData));
}

TINT APropSprinkler::HandleAnimationEvents(AAnimatableObject *a_pObject, AAnimationEventList *a_pData)
{
    TINT iCount = a_pData->Size();
    for (TINT i = 0; i < iCount; i++) {
        if (a_pData->m_aEvents[i].m_iKind == AAnimationEvent::BREAKPOINT)
            OnFireBreakpoint(a_pObject, (AAnimationBreakpointFrame *)a_pData->m_aEvents[i].m_pBreakpoint);
    }
    return 1;
}

void APropSprinkler::OnFireBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpointFrame *a_pFrame)
{
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (a_pFrame->GetClass() == pClass) {
        if (a_pFrame->m_strName == g_strStartFiring)
            m_pWeapon->StartFiring(0);
        else if (a_pFrame->m_strName == g_strStopFiring)
            m_pWeapon->StopFiring();
    }
}

void APropSprinkler::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (m_iSpraying)
        Stop();
    else if (m_ucEntityBits & 0x10)
        Start();
    m_iSpraying ^= 1;
}

void APropSprinkler::GetIceCubeSize(TVector4 &a_rOut)
{
    TVector4 v(0.5f, 0.5f, 1.4f, 1.0f);
    a_rOut = v;
}

// A stand-in for a stripped member: the original's .rodata has an
// unreferenced -1.0f after GetIceCubeSize's constants. The real body is unknown.
TSTRIPPED TFLOAT APropSprinkler::UnkStripped()
{
    return -1.0f;
}

void APropSprinkler::OnFrozen(TINT a_iFrozen)
{
    if (a_iFrozen) {
        Stop();
        m_iSpraying = 0;
    } else {
        Start();
        m_iSpraying = 1;
    }
}

void APropSprinkler::OnVisibilityChanged(TBOOL a_bOn)
{
    ANTWorldEntity::OnVisibilityChanged(a_bOn);

    if (m_iSpraying) {
        if (a_bOn)
            Start();
        else
            Stop();
    }
}

void APropSprinkler::Start()
{
    m_pAnimatable->PlayAnimation(g_strAnimMove);
}

void APropSprinkler::Stop()
{
    m_pWeapon->StopFiring();
    m_pAnimatable->KillAllAnimations();
}
