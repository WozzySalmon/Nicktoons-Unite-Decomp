// Unit 0x7F0A87F4-0x7F0A9A08 (was game/Unk7F0A87F4.cpp): ASandy
// (include/game/ASandy.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/ASandy.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/ANTWorldEntity.h"
#include "game/AWaypointEntity.h"
#include "game/ASSeq.h"
#include "game/AAnimatableObject.h"
#include "game/AAIBehaviour.h"
#include "game/ASSeqController.h"
#include "game/ARandom.h"
#include "game/AMotorComponent.h"
#include "game/ASandyBehaviourEscort.h"
#include "game/ASanyEscortSchedule.h"
#include "game/AMotorComponentView.h"
#include "game/APlayerBehaviour.h"
#include "game/AEntityParams.h"
#include "game/AHudElementManager.h"
#include "game/APlayerManager.h"
#include "game/AShadowManagerView.h"
#include "game/AWorldStateView.h"
#include "game/AAINetwork.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AGameplayData.h"
#include "game/AHudData.h"
#include "game/ASandyHudBar.h"
#include "game/ADizzyStars.h"
#include "game/ANickToonsWorldState.h"
#include "game/ALocationIcon.h"
#include "toshi/TPString8Static.h"
#include "toshi/TColor.h"
#include "toshi/TStringManager.h"
#include "toshi/TMemory.h"
#include "game/AGUIFadingPicture.h"

#include "toshi/TTextureFactory.h"

// The closest-node vector's Size() is copied out of line here.
template <>
TINT T2Vector<AAINodeHash::NodeRef, AAINetwork::MAX_NODES>::Size() const;


extern TPString8 g_strAnimFollow __asm__("g_strDeathIdle");
extern TPString8 g_strAnimFollowCheck __asm__("g_strDeathStart");

TClass *ASandy::GetClass() const { return &ms_oClass; }

TObject *ASandy::CreateTObject()
{
    return new ASandy("sandy");
}

TObject *ASandy::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) ASandy("sandy");
}

void ASandy::InitialiseClass() {}

void ASandy::DeinitialiseClass() {}

TClass ASandy::ms_oClass("ASandy", &AFriendEntity::ms_oClass, ASandy::CreateTObject,
                         ASandy::CreateTObjectInPlace, ASandy::InitialiseClass,
                         ASandy::DeinitialiseClass, 0x10000, sizeof(ASandy), 16);

// Sandy's animation names, and the colour of her icon (set by the static
// initialiser, after the strings).
static TPString8Static s_strEscortIdleLp __asm__("s_strEscortIdleLp") = "escort_idle_lp";
static TPString8Static s_strFollowMe __asm__("s_strFollowMe") = "follow_me";
static TPString8Static s_strIdleLp __asm__("s_strIdleLp") = "idle_lp";
static TINT s_iIconColour __asm__("s_iIconColour_ASandy") = TColor(0xFFC4007F).m_uiValue;

ASandy::ASandy(const TCHAR *a_szName)
    : AFriendEntity(TPString8::Create(TStringPools::GetTPString8Pool(), a_szName, 0))
{
    m_pLocationIcon = TNULL;
    m_iShowsLocationIcon = 0;
    m_strTargetPath.m_oRef.m_pPtr = TNULL;
    m_pPathNode = TNULL;
    m_iInSequence = 0;

    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    SetPlayerControlled(0);

    m_oComponents.m_pMotor->SetMaxSpeed(2.0f);
    m_fEntityRadius = 0.4f;
    SetHalfSize(TVector4(0.25f, 0.6f, 0.25f, 1.0f));
    SetVisible(1);
    AShadowManagerView::ms_pSingleton->AddShadow(this, 0.85f);
    m_fMoveSpeed = 2.5f;
    m_fSpeed = 1.2f;

    m_iMaxHealth = m_iHealth = AGameplayData::ms_pSingleton->m_pHealth->m_iSandy;

    SetHudElement(new ASandyHudBar(this));
    m_pHudElement->ShowElement(0);

    ASandyHudBar *pHud = m_pHudElement;
    TUINT32 uiColour = ((TUINT32)(TINT)(AHudData::ms_pSingleton->m_pPlayers->m_fIconRed * 255.0f) << 24) |
                       ((TUINT32)(TINT)(AHudData::ms_pSingleton->m_pPlayers->m_fIconGreen * 255.0f) << 16) |
                       ((TUINT32)(TINT)(AHudData::ms_pSingleton->m_pPlayers->m_fIconBlue * 255.0f) << 8) | 0xFF;
    pHud->m_pShown->m_uiBaseColour = uiColour;
    pHud->m_pShown->m_uiColourNow = uiColour;
    m_pHudElement->m_pShown->m_fColourSpeed = AHudData::ms_pSingleton->m_pPlayers->m_fIconOffsetY;

    m_pDizzyStars = new ADizzyStars(this, -0.6f);
    m_strActorName = "sandy";
    m_ucEntityBits |= 0x40;
}

ASandy::~ASandy()
{
    if (m_pDizzyStars != TNULL)
        delete m_pDizzyStars;

    if (m_pLocationIcon != TNULL)
        delete m_pLocationIcon;
}

void *ASandy::CreateBehaviour()
{
    ASandyBehaviourEscort *pBehaviour =
        static_cast<ASandyBehaviourEscort *>(ASandyBehaviourEscort::ms_oClass.CreateObject());
    pBehaviour->SetOwner(this);
    pBehaviour->m_pOwner = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void ASandy::CreateSchedule()
{
    ASanyEscortSchedule *pSchedule =
        static_cast<ASanyEscortSchedule *>(ASanyEscortSchedule::ms_oClass.CreateObject());
    pSchedule->SetOwner(this);
    pSchedule->m_pOwner = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void ASandy::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    a_pProperties->GetString(m_strTargetPath, "TargetPath");
}

void ASandy::PostCreate()
{
    m_pPathNode = ANTWorldEntity::FindEntity(m_strTargetPath);
    m_oComponents.m_pBehaviour->SetPathNode(m_pPathNode);
    m_pLocationIcon = new ALocationIcon(this, GetFaceName());
    m_pLocationIcon->SetFrameColour(s_iIconColour);
    ANTCharEntity::PostCreate();
}

void ASandy::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iIntroOver == 0 && ASSeqController::ms_pSingleton->IsPlaying() == 0) {
        m_iIntroOver = 1;
        OnIntroOver();
    }
    if (m_pLocationIcon != TNULL) {
        TBOOL bFlag = 0;
        if (ASSeqController::ms_pSingleton->IsPlaying() == 0) {
            if (IsVisible() != 0 && m_iShowsLocationIcon != 0)
                bFlag = 1;
        }
        m_pLocationIcon->m_iEnabled = bFlag;
    }

    if (m_ucEntityBits & 0x10)
        m_fMoveSpeed = 2.5f;
    else
        m_fMoveSpeed = 12.0f;
    m_oComponents.m_pMotor->SetMaxSpeed(m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed);

    if (m_iPendingLife != 0) {
        if (m_pHudElement != TNULL)
            m_pHudElement->m_pShown->StartColourAnimation(1, 0);
        UpdatePendingLife(a_fDeltaTime);
    }
    m_pDizzyStars->Update(a_fDeltaTime);

    if (GetState() == 0x6C ||
        (GetState() == 2 && ASSeqController::ms_pSingleton->IsPlaying() == 0)) {
        TVector4 vDiff = APlayerManager::ms_pSingleton->GetCentre() - GetTranslation();
        vDiff.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDiff);
    }

    if (m_fIdleDelay > 0.0f)
        m_fIdleDelay -= a_fDeltaTime;
    AFriendEntity::Tick(a_fDeltaTime);
}


void ASandy::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    TPString8 *pAnim = &pFrame->m_strName;
    if (pAnim->GetPtr() == g_strAnimFollowCheck.GetPtr()) {
        m_pAnimatable->PlayAnimation(g_strAnimFollow);
        return;
    }
    if (pAnim->GetPtr() == s_strFollowMe.m_oString.GetPtr()) {
        if (m_fIdleDelay < 0.0f)
            m_fIdleDelay = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(1.0f, 2.0f);
        return;
    }
    ANTCharEntity::OnAnimationEnd(a_pBreakpoint, a_pEntry);
}

void ASandy::SetState(TINT a_iState, TFLOAT a_fTime)
{
    ANTCharEntity::SetState(a_iState, a_fTime);
    if (a_iState == 0x83 && m_pAnimatable->IsPlayingAnimation(g_strAnimFollowCheck) == 0)
        m_pAnimatable->PlayAnimation(g_strAnimFollowCheck);
}

void ASandy::PlayStateAnimation(TINT a_iUnk)
{
    if (GetState() == 2) {
        m_fIdleDelay = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(1.0f, 2.0f);
        return;
    }
    ANTCharEntity::PlayStateAnimation(a_iUnk);
}

void ASandy::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (GetState() == 0x6C ||
        (GetState() == 2 && ASSeqController::ms_pSingleton->IsPlaying() == 0)) {
        if (m_fIdleDelay < 0.0f && IsPathOffNetwork() != 0 &&
            static_cast<ASandyBehaviourEscort *>(static_cast<AAIBehaviour *>(m_oComponents.m_pBehaviour))->GetEscortFlag() == 0 &&
            m_iInSequence == 0) {
            if (m_pAnimatable->IsPlayingAnimation(s_strFollowMe.m_oString) == 0) {
                m_pAnimatable->PlayAnimation(s_strFollowMe.m_oString);
                TVector4 vDiff = APlayerManager::ms_pSingleton->GetCentre() - GetTranslation();
                vDiff.NormaliseXZ();
                m_oComponents.m_pMotor->SetFacing(vDiff);
                SayFollowMe();
            }
        } else if (m_pAnimatable->IsPlayingAnimation(s_strEscortIdleLp.m_oString) == 0 &&
                   m_pAnimatable->IsPlayingAnimation(s_strFollowMe.m_oString) == 0) {
            m_pAnimatable->PlayAnimation(s_strEscortIdleLp.m_oString);
        }
    } else {
        ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
    }
}

// The node search of IsPathOffNetwork: at most 10 nodes within 6.0 of a waypoint.
static TINT s_iWaypointMaxNodes __asm__("s_iWaypointMaxNodes") = 10;
static TFLOAT s_fWaypointNodeRange __asm__("s_fWaypointNodeRange") = 6.0f;

TBOOL ASandy::IsPathOffNetwork()
{
    AWaypointEntity *pEntity = static_cast<AWaypointEntity *>(m_oComponents.m_pBehaviour->GetPathNode());
    while (pEntity != TNULL) {
        TVector4 vec = pEntity->m_vTranslation;
        AAINetwork::ClosestNodes &rNodes = AAINetwork::GetSingleton()->GetClosestNodes2(vec, s_iWaypointMaxNodes, s_fWaypointNodeRange, 0x80);
        if (rNodes.Size() > 0)
            return 0;
        pEntity = pEntity->m_pNextInPath;
    }
    return TTRUE;
}

void ASandy::GetTurnSettings(TINT a_iUnk, TVector4 &a_rOut)
{
    static const TFLOAT s_afTurnSettings[4] = { 1.0f, 0.1f, 2.5f, 9.0f };
    a_rOut = *(const TVector4 *)s_afTurnSettings;
}

void ASandy::OnDeath()
{
    if (m_pDizzyStars->m_iShown == 0)
        m_pDizzyStars->Start();
    AFriendEntity::OnDeath();
    ((ANickToonsWorldState *)AWorldStateView::ms_pSingleton)->OnEscortFailed(AInputDeviceManager::ms_pSingleton->GetFirstDevice());
}

TBOOL ASandy::IsPlayingFollowMe()
{
    return m_pAnimatable->IsPlayingAnimation(s_strFollowMe.m_oString);
}

void ASandy::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    ASandyBehaviourEscort *pBehaviour = static_cast<ASandyBehaviourEscort *>(static_cast<AAIBehaviour *>(m_oComponents.m_pBehaviour));
    ASandyCommand *pCommand = static_cast<ASandyCommand *>(a_pUnk2);
    if (pCommand != TNULL) {
        switch (pCommand->m_iCommand) {
        case 0:
            if (pBehaviour->GetEscortFlag() == 0)
                pBehaviour->SetEscortFlag();
            return;
        case 1:
            break;
        case 2: {
            ANTWorldEntity *pTarget = pCommand->m_pTarget;
            SetPosition(pTarget->m_vTranslation);
            ResetComponents();
            m_pPathNode = pTarget;
            pBehaviour->SetPathNode(pTarget);
            pBehaviour->SetEscortFlag();
            m_iShowsLocationIcon = 0;
            return;
        }
        }
    }
    if (pBehaviour->GetEscortFlag() != 0) {
        pBehaviour->ClearEscortFlag();
        m_iShowsLocationIcon = 1;
    }
}

TBOOL ASandy::SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    if (a_iUnk1 == TNULL) {
        const TCHAR *szName = a_pUnk2->GetName();
        if (TStringManager::String8CompareNoCase(szName, "L5_CS_TXT2") == 0) {
            ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(),
                                                          "NToons Entity Instance05", 0));
            m_iInDeathZone = 1;
            SetVisible(0);
            m_iShowsLocationIcon = 0;
            HideHudElement();
            m_iInSequence = 1;
            if (m_pHudElement != TNULL) {
                AHudElementManager::ms_pSingleton->RemoveMessageBox(m_pHudElement);
                if (m_pHudElement != TNULL)
                    delete m_pHudElement;
                m_pHudElement = TNULL;
            }
        }
    }
    return ANTCharEntity::SetInSequence(a_iUnk1, a_pUnk2, a_iUnk3);
}

void ASandy::OnIntroOver()
{
    m_pHudElement->Unk7F017438(1);
}

template <>
TINT T2Vector<AAINodeHash::NodeRef, AAINetwork::MAX_NODES>::Size() const
{
    return m_iNumElements;
}
