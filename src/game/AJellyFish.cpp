// Unit 0x7F0D38A4-0x7F0D531C (was game/AJellyFish.cpp): AJellyFish
// (include/game/AJellyFish.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TClass.h"
#include "toshi/T2SList.h"
#include "toshi/TRef.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/APlayerBehaviour.h"
#include "game/AJellyFish.h"
#include "game/ADoodleLure.h"
#include "game/AJellyFishBehaviour.h"
#include "game/AJellyFishSchedule.h"
#include "game/AStaticMotor.h"
#include "game/AAINavigator.h"
#include "game/APropTramp.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AShadowManager.h"
#include "game/ACollisionManager2.h"

// Pooled strings built by this unit's static initialiser (in this order).
static TPString8Static s_strAJellyFishName = "jellyfish";
static TPString8Static s_strAJellyFishIdle = "idle_lp";
static TPString8Static s_strAJellyFishWalk = "walk_lp";
static TPString8Static s_strAJellyFishRun = "run_lp";
static TPString8Static s_strAJellyFishRecoil = "recoil";
static TPString8Static s_strAJellyFishBounce = "anim_bounce";
static TPString8Static s_strAJellyFishZap = "jellyfishzap";
static TPString8Static s_strAJellyFishStunned = "jellyfish_stunned";
static TPString8Static s_strAJellyFishStunnedLp = "jellyfish_stunned_lp";
static TPString8Static s_strAJellyFishAwake1 = "jellyfish_awake1";
static TPString8Static s_strAJellyFishAwake2 = "jellyfish_awake2";
static TPString8Static s_strAJellyFishMat = "mat";

TDEFINE_CLASS(AJellyFish, APropPlatform, 0x10000, 16);

AJellyFish::AJellyFish()
    : APropPlatform(s_strAJellyFishName.m_oString, 1)
{
    m_iWaypoint = -1;
    SetVisible(1);
    CreateBehaviour();
    CreateSchedule();
    CreateMotor();
    ResetComponents();
    APropPlatform::SetHalfSize(TVector4(0.64f, 1.0f, 0.64f, 1.0f));
    m_fEntityRadius = 1.0f;
    m_fSpeed = 0.9f;
    SetStage(0);

    m_pTramp = new APropTramp(TPString8::Create(TStringPools::GetTPString8Pool(), "jellyfish_giant", TNULL), 0);
    m_pTramp->m_fBounceSpeed = 3.5f;
    m_pTramp->SetVisible(0);
    m_pTramp->SetInHash(0);
    m_pTramp->m_pCollision->m_iFlags = g_uiSolidCollisionFlags;
    m_pTramp->m_iCollisionFlags = g_uiSolidCollisionFlags;
    m_pDoodleLure = TNULL;
    AShadowManager::ms_pSingleton->AddShadow(this, 1.85f);
}

AJellyFish::~AJellyFish()
{
    delete m_pTramp;
}

void AJellyFish::ProcessParams(AEntityParams *a_pProperties)
{
    APropPlatform::ProcessParams(a_pProperties);
    m_iMoveMode = 0;
    m_iTriggered = 1;
}

void AJellyFish::SelectSchedule()
{
    m_oComponents.m_pBehaviour->SelectSchedule();
}

TObject *AJellyFish::CreateBehaviour()
{
    AJellyFishBehaviour *pBehaviour = (AJellyFishBehaviour *)AJellyFishBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(this);
    pBehaviour->m_pOwner = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AJellyFish::CreateSchedule()
{
    AJellyFishSchedule *pSchedule = (AJellyFishSchedule *)AJellyFishSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(this);
    pSchedule->m_pOwner = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void AJellyFish::CreateMotor()
{
    AStaticMotor *pMotor = (AStaticMotor *)AStaticMotor::ms_oClass.CreateObject();
    pMotor->SetOwner(this);
    pMotor->m_pOwner = this;
    pMotor->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pMotor);
}

void AJellyFish::CreateNavigator()
{
    AAINavigator *pNavigator = (AAINavigator *)AAINavigator::ms_oClass.CreateObject();
    pNavigator->SetOwner(this);
    pNavigator->m_pOwner = this;
    pNavigator->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pNavigator);
}

void AJellyFish::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iLOD != 0)
        return;

    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_pTramp->m_iBouncing == 2) {
        m_pTramp->Tick(a_fDeltaTime);
        return;
    }

    if (m_pDoodleLure != TNULL) {
        TVector4 vGoal = m_pDoodleLure->GetDoodlePosition();
        if (TVector4::VEC_ZERO.IsEqual(vGoal) != 0) {
            m_pDoodleLure = TNULL;
            EndMove(1);
        }
    }

    UpdateIdleAnimation(a_fDeltaTime);
    UpdateFacing(a_fDeltaTime);

    switch (GetState()) {
    case 0x31:
        if ((TVector4::VEC_ZERO == m_vMoveTo) != TTRUE) {
            MoveTowards(m_vMoveFrom, m_vMoveTo, a_fDeltaTime);
        }
        break;
    case 0x2D:
        if (m_iFishState == 0 || m_iFishState == 5)
            CheckContact();
        break;
    }
}

void AJellyFish::CheckContact()
{
    ACollisionObject *pResult = ACollisionManager2::ms_pSingleton->CollideAABB(m_vTranslation, GetHalfSize(), m_pCollision, TNULL, 0, -0x93, 0x27);
    if (pResult == TNULL)
        return;

    if ((TUINT32)(pResult->m_iOwnerKind - 1) > 1)
        return;

    // The hit stores the entity's TObject; the entity starts 0x18 before it.
    TObject &rObject = *pResult->m_pOwner;
    ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
    if (m_oComponents.m_pBehaviour->IsTargetValid(static_cast<ANTCharEntity *>(&rEntity)) != 0)
        rEntity.HandleMessage(static_cast<TObject *>(this), 0x41, &m_vTranslation);
}

void AJellyFish::SetStage(TINT a_iFishState)
{
    m_iFishState = a_iFishState;
    if (a_iFishState == 2) {
        m_pTramp->SetMatrix(GetTransform());
        m_pTramp->SetPosition(m_vTranslation);
    }
}

void AJellyFish::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    const TClass *pCharClass = &ANTCharEntity::ms_oClass;
    if (a_rObject.GetClass()->IsA(pCharClass) == 0)
        return;

    TINT iState = m_iFishState;
    switch (iState) {
    case 0:
    case 5: {
        if (GetState() == 0x2D)
            break;

        ANTEntityComponent *pComponent = FindComponent<AJellyFishSchedule>();
        ((AJellyFishSchedule *)pComponent)->StartSchedule(0x29);
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
        rEntity.HandleMessage(static_cast<TObject *>(this), 0x41, &m_vTranslation);
        break;
    }
    case 2:
        if (s_strAJellyFishMat.m_oString.GetPtr() != (a_pGroup)->GetPtr())
            break;
        m_pTramp->SetPosition(m_vTranslation);
        m_pTramp->OnTouched(a_rObject, a_pPosition, a_pNormal, a_pGroup);
        if (m_pTramp->m_iBouncing == 1) {
            m_pTramp->m_iBouncing = iState;

            ANTEntityComponent *pComponent = FindComponent<AJellyFishSchedule>();
            ((AJellyFishSchedule *)pComponent)->StartSchedule(0x2C);
        }
        break;
    }
}

void AJellyFish::OnSteppedOn(ANTWorldEntity *a_pEntity)
{
    if (m_iFishState != 0 && m_iFishState != 5)
        return;
    if (GetState() == 0x2D)
        return;

    ANTEntityComponent *pComponent = FindComponent<AJellyFishSchedule>();
    ((AJellyFishSchedule *)pComponent)->StartSchedule(0x29);
    a_pEntity->HandleMessage(static_cast<TObject *>(this), 0x41, &m_vTranslation);
}

void AJellyFish::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (GetState() == 0x83)
        return;
    m_oComponents.m_pBehaviour->HandleMessage((TObject *)a_pSender, a_iMessage, *a_pPosition);
}

void AJellyFish::SetState(TINT a_iState, TFLOAT a_fUnk)
{
    if (a_iState == GetState())
        return;

    ANTWorldEntity::SetState(a_iState, a_fUnk);
    PlayStateAnimation(a_iState);
}

void AJellyFish::UpdateFacing(TFLOAT a_fDeltaTime)
{
    TVector4 vDir = m_oComponents.m_pMotor->GetFacing();
    vDir.NormaliseXZ();

    TFLOAT fOut = 0.5f;
    this->TurnToDirection(vDir, a_fDeltaTime, fOut, 0.05f, g_fPi, 0.1f, 1.0f, 18.0f);

    m_pAnimatable->GetModelRef()->SetPositionAndDirection(m_vTranslation, GetFacing());
}

void AJellyFish::StartMove(const TVector4 &a_rFrom, const TVector4 &a_rTo, TVector4 &a_rOut)
{
    APropPlatform::GetStep(a_rFrom, a_rTo, &a_rOut, m_fSpeed);

    m_vMoveFrom = a_rFrom;
    m_vMoveTo = a_rTo;
    m_vStep = a_rOut;

    TVector4 vDir = a_rTo - a_rFrom;
    vDir.NormaliseXZ();
    m_oComponents.m_pMotor->SetFacing(vDir);
}

void AJellyFish::PlayStateAnimation(TINT a_iState)
{
    switch (a_iState) {
    case 2:
        switch (m_iFishState) {
        case 2: PlayLoopingAnimation(s_strAJellyFishStunnedLp.m_oString); break;
        case 3: PlayLoopingAnimation(s_strAJellyFishAwake1.m_oString); break;
        case 4: PlayLoopingAnimation(s_strAJellyFishAwake2.m_oString); break;
        }
        break;
    case 0x2F: PlayLoopingAnimation(s_strAJellyFishAwake2.m_oString); break;
    case 3: PlayLoopingAnimation(s_strAJellyFishRecoil.m_oString); break;
    case 0x2E: PlayLoopingAnimation(s_strAJellyFishStunned.m_oString); break;
    case 0x2D: PlayLoopingAnimation(s_strAJellyFishZap.m_oString); break;
    case 0x31: PlayLoopingAnimation(s_strAJellyFishWalk.m_oString); break;
    case 0x30: m_pAnimatable->PlayAnimation(s_strAJellyFishBounce.m_oString); break;
    }
}

TBOOL AJellyFish::PlayLoopingAnimation(const TPString8 &a_rName)
{
    if (m_pAnimatable->IsPlayingAnimation(a_rName) == 0) {
        m_pAnimatable->PlayAnimation(a_rName);
        return TFALSE;
    }
    return TTRUE;
}

void AJellyFish::UpdateIdleAnimation(TFLOAT a_fDeltaTime)
{
    if (GetState() != 2)
        return;
    switch (m_iFishState) {
    case 2: PlayLoopingAnimation(s_strAJellyFishStunnedLp.m_oString); break;
    case 0: PlayLoopingAnimation(s_strAJellyFishIdle.m_oString); break;
    case 3: PlayLoopingAnimation(s_strAJellyFishAwake1.m_oString); break;
    case 4: PlayLoopingAnimation(s_strAJellyFishAwake2.m_oString); break;
    }
}

TINT AJellyFish::ChooseDestination()
{
    if (m_pDoodleLure != TNULL) {
        TVector4 vDir = GetTranslation() - m_pDoodleLure->GetDoodlePosition();
        vDir.Normalise();
        vDir.Multiply(m_fEntityRadius);
        TVector4 vResult = m_pDoodleLure->GetDoodlePosition() + vDir;
        m_vMoveTo = vResult;
        m_iWaypoint = 2;
        return 1;
    }

    if (m_oEntries.Size() > 1) {
        if (m_iEntry + 1 >= m_oEntries.Size())
            m_vMoveTo = m_oEntries.Data()[0].m_oPosition.m_oPos;
        else
            m_vMoveTo = m_oEntries.Data()[m_iEntry + 1].m_oPosition.m_oPos;
        m_iWaypoint = 1;
        return 1;
    }

    m_vMoveTo = TVector4::VEC_ZERO;
    m_iWaypoint = -1;
    return 0;
}

void AJellyFish::EndMove(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_pDoodleLure != TNULL)
            ClearLure(m_pDoodleLure);
        if (m_iWaypoint == 1) {
            m_iEntry++;
            if (m_iEntry >= m_oEntries.Size() - 1)
                m_iEntry = 0;
        }
    }
    ResetArrival();
    m_iWaypoint = -1;
    m_iUnk1F0 = 0;
    m_vStep = TVector4::VEC_ZERO;
    m_vMoveFrom = TVector4::VEC_ZERO;
    m_vMoveTo = TVector4::VEC_ZERO;
    SetState(2, -1.0f);
}

void AJellyFish::SetLure(ADoodleLure *a_pLure)
{
    if (m_pDoodleLure == TNULL) {
        m_pDoodleLure = a_pLure;
        m_iUnk1F0 = 0;

        ANTEntityComponent *pComponent = FindComponent<AJellyFishSchedule>();
        ((AJellyFishSchedule *)pComponent)->StartSchedule(0x2E);
        return;
    }

    TVector4 vNew = a_pLure->GetDoodlePosition();
    TFLOAT fNew = TVector4::DistanceSq(vNew, m_vTranslation);
    TVector4 vOld = m_pDoodleLure->GetDoodlePosition();
    TFLOAT fOld = TVector4::DistanceSq(vOld, m_vTranslation);
    if (fNew >= fOld)
        return;

    m_pDoodleLure = a_pLure;
    m_iUnk1F0 = 0;

    ANTEntityComponent *pComponent = FindComponent<AJellyFishSchedule>();
    ((AJellyFishSchedule *)pComponent)->StartSchedule(0x2E);
}

void AJellyFish::ClearLure(ADoodleLure *a_pUnk)
{
    if (m_pDoodleLure == a_pUnk)
        m_pDoodleLure = TNULL;
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT AJellyFish_StrippedMinusOne() { return -1.0f; }
