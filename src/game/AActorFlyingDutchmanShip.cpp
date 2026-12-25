// Unit 0x7F19EB88-0x7F19FD18 (was game/AActorFlyingDutchmanShip.cpp):
// AActorFlyingDutchmanShip (include/game/AActorFlyingDutchmanShip.h).

#include <new>
// No code here uses these, but the original's .rodata has TRenderName's ""
// and "[ERROR]" string and the two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "game/AActorFlyingDutchmanShip.h"
#include "game/ANamedAnimationSet.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "toshi/TSkeleton.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ASSeq.h"

// The pooled strings are this unit's own TPString8Statics, in the order of
// the original's static initialiser. Declared here and defined at the end so
// the TClass is constructed first.
extern TPString8Static s_strDutchmanShipRig;
extern TPString8Static s_strDMAnchor;
extern TPString8Static s_strDutchmansShip;
extern TPString8Static s_strFDutchman;
extern TPString8Static s_strL6CS2;
extern TPString8Static s_strSails;

extern T2GlobalAllocator g_oGlobalAllocator __asm__("g_oGlobalAllocator");
extern ANamedAnimationSettings g_oDefaultAnimationSettings;

TDEFINE_CLASS(AActorFlyingDutchmanShip, ANTWorldEntityAnimated, 0x10000, 16);

AActorFlyingDutchmanShip::AActorFlyingDutchmanShip()
    : ANTWorldEntityAnimated(s_strDutchmanShipRig.m_oString)
{
    m_strActorName = "dutchman_ship";

    m_iShipBone = m_pAnimatable->GetModelRef()->GetBone(TString8("ch_ship"));
    m_iAnchorBone = m_pAnimatable->GetModelRef()->GetBone(TString8("locator_anchor"));
    m_iLocator1 = m_pAnimatable->GetModelRef()->GetBone(TString8("locator01"));
    m_iLocator2 = m_pAnimatable->GetModelRef()->GetBone(TString8("locator02"));
    m_iLocator3 = m_pAnimatable->GetModelRef()->GetBone(TString8("locator03"));
    m_iLocator4 = m_pAnimatable->GetModelRef()->GetBone(TString8("locator04"));

    AAnimatableObjectManagerView *pManager = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pManager->FindType(&s_strDMAnchor.m_oString);
    if (pFound == TNULL)
        m_pAnchor = (AAnimatableObject *)pManager->CreateObjectFromModel(s_strDMAnchor.m_oString.GetString8().m_pBuffer, (TINT)this, 0);
    else
        m_pAnchor = (AAnimatableObject *)pManager->CreateObjectFromType(pFound, (TINT)this, 0);

    m_pAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSet *pSet = m_pAnchor->m_oAnimations.GetNamedAnimationSet();

    pFound = pManager->FindType(&s_strSails.m_oString);
    if (pFound == TNULL)
        m_pSails = (AAnimatableObject *)pManager->CreateObjectFromModel(s_strSails.m_oString.GetString8().m_pBuffer, (TINT)this, 0);
    else
        m_pSails = (AAnimatableObject *)pManager->CreateObjectFromType(pFound, (TINT)this, 0);

    pSet->RemoveAnimation(m_pAnimation);
    m_pAnimation->Create(&s_strL6CS2.m_oString, m_pAnchor->GetModelRef()->GetSkeleton(), g_oDefaultAnimationSettings);
    pSet->AddAnimation(m_pAnimation);

    m_pAnchor->SetVisible(0);
    m_pSails->SetVisible(0);

    m_pAnimatable->GetModelRef()->SetCallback(&ANTWorldEntity::UpdateAttachmentsCallback, this);

    m_pDutchman = ANTWorldEntity::FindEntity(s_strFDutchman.m_oString);
    m_pShip = ANTWorldEntity::FindEntity(s_strDutchmansShip.m_oString);
    SetVisible(0);
}

AActorFlyingDutchmanShip::~AActorFlyingDutchmanShip()
{
    if (m_pAnchor) {
        m_pAnchor->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pAnimation);
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pAnchor);
    }
    if (m_pSails)
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pSails);
    if (m_pAnimation)
        delete m_pAnimation;
}

void AActorFlyingDutchmanShip::PostCreate()
{
    m_pDutchman = ANTWorldEntity::FindEntity(s_strFDutchman.m_oString);
    m_pShip = ANTWorldEntity::FindEntity(s_strDutchmansShip.m_oString);
}

void AActorFlyingDutchmanShip::UpdateAttachments()
{
    if (IsVisible() == 0)
        return;

    TMatrix44 mTransform;

    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_iShipBone, mTransform);
    }
    mTransform.RotateY2(g_fPi);
    m_pShip->SetMatrix(mTransform);

    {
        TRef<AModelInstance> oModel(m_pSails->GetModelRef());
        oModel->SetMatrix(mTransform);
    }

    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_iLocator1, mTransform);
    }
    mTransform.RotateX2(-g_fHalfPi);
    mTransform.RotateY2(g_fPi);
    m_pDutchman->SetMatrix(mTransform);

    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_iAnchorBone, mTransform);
    }
    mTransform.RotateX2(-g_fHalfPi);
    mTransform.RotateY2(g_fPi);

    {
        TRef<AModelInstance> oModel(m_pAnchor->GetModelRef());
        oModel->SetMatrix(mTransform);
    }
}

void AActorFlyingDutchmanShip::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    m_pAnchor->Update(a_fDeltaTime);
    m_pSails->Update(a_fDeltaTime);

    TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
    oModel->GetSkeletonInstance()->UpdateState();
}

TBOOL AActorFlyingDutchmanShip::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    m_pAnchor->SetVisible(a_iStart);
    m_pSails->SetVisible(a_iStart);
    return ANTWorldEntityAnimated::SetInSequence(a_iStart, a_pSeq, a_iActor);
}

TBOOL AActorFlyingDutchmanShip::StartSeqCommand(TINT a_iType, void *a_pCommand)
{
    if (a_iType == ASSeq::COMMAND_PLAYANIM)
        m_pAnchor->PlayAnimation(s_strL6CS2.m_oString);
    return ANTWorldEntityAnimated::StartSeqCommand(a_iType, a_pCommand);
}

TPString8Static s_strDutchmanShipRig = "dutchmanShip_rig";
TPString8Static s_strDMAnchor = "DM_anchor";
TPString8Static s_strDutchmansShip = "Dutchmans_ship";
TPString8Static s_strFDutchman = "FDutchman";
TPString8Static s_strL6CS2 = "L6_CS2";
TPString8Static s_strSails = "SB_FDM_Sails";
