// Unit 0x7F19EB88-0x7F19FD18 (was game/Unk7F19EB88.cpp):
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

// The pooled strings are this unit's own TPString8Statics, in the order of
// the original's static initialiser. Declared here and defined at the end so
// the TClass is constructed first.
extern TPString8Static s_strDutchmanShipRig;
extern TPString8Static s_strDMAnchor;
extern TPString8Static s_strDutchmansShip;
extern TPString8Static s_strFDutchman;
extern TPString8Static s_strL6CS2;
extern TPString8Static s_strSails;

extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");
extern ANamedAnimationSettings lbl_800E8B40;

TDEFINE_CLASS(AActorFlyingDutchmanShip, ANTWorldEntityAnimated, 0x10000, 16);

AActorFlyingDutchmanShip::AActorFlyingDutchmanShip()
    : ANTWorldEntityAnimated(s_strDutchmanShipRig.m_oString)
{
    m_strUnk8 = "dutchman_ship";

    m_iUnk150 = m_pAnimD0->GetModelRef()->GetBone(TString8("ch_ship"));
    m_iUnk154 = m_pAnimD0->GetModelRef()->GetBone(TString8("locator_anchor"));
    m_iUnk158 = m_pAnimD0->GetModelRef()->GetBone(TString8("locator01"));
    m_iUnk15C = m_pAnimD0->GetModelRef()->GetBone(TString8("locator02"));
    m_iUnk160 = m_pAnimD0->GetModelRef()->GetBone(TString8("locator03"));
    m_iUnk164 = m_pAnimD0->GetModelRef()->GetBone(TString8("locator04"));

    AAnimatableObjectManagerView *pManager = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pManager->FindType(&s_strDMAnchor.m_oString);
    if (pFound == TNULL)
        m_pUnk16C = (AAnimatableObject *)pManager->CreateObjectFromModel(s_strDMAnchor.m_oString.GetString8().m_pBuffer, (TINT)this, 0);
    else
        m_pUnk16C = (AAnimatableObject *)pManager->CreateObjectFromType(pFound, (TINT)this, 0);

    m_pUnk178 = new ANamedAnimation(&lbl_80197624);
    ANamedAnimationSet *pSet = m_pUnk16C->m_oUnk18.GetNamedAnimationSet();

    pFound = pManager->FindType(&s_strSails.m_oString);
    if (pFound == TNULL)
        m_pUnk170 = (AAnimatableObject *)pManager->CreateObjectFromModel(s_strSails.m_oString.GetString8().m_pBuffer, (TINT)this, 0);
    else
        m_pUnk170 = (AAnimatableObject *)pManager->CreateObjectFromType(pFound, (TINT)this, 0);

    pSet->RemoveAnimation(m_pUnk178);
    m_pUnk178->Create(&s_strL6CS2.m_oString, m_pUnk16C->GetModelRef()->GetSkeleton(), lbl_800E8B40);
    pSet->AddAnimation(m_pUnk178);

    m_pUnk16C->SetVisible(0);
    m_pUnk170->SetVisible(0);

    m_pAnimD0->GetModelRef()->SetCallback(&ANTWorldEntity::UpdateAttachmentsCallback, this);

    m_pUnk168 = ANTWorldEntity::FindEntity(s_strFDutchman.m_oString);
    m_pUnk174 = ANTWorldEntity::FindEntity(s_strDutchmansShip.m_oString);
    SetVisible(0);
}

AActorFlyingDutchmanShip::~AActorFlyingDutchmanShip()
{
    if (m_pUnk16C) {
        m_pUnk16C->m_oUnk18.GetNamedAnimationSet()->RemoveAnimation(m_pUnk178);
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pUnk16C);
    }
    if (m_pUnk170)
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pUnk170);
    if (m_pUnk178)
        delete m_pUnk178;
}

void AActorFlyingDutchmanShip::PostCreate()
{
    m_pUnk168 = ANTWorldEntity::FindEntity(s_strFDutchman.m_oString);
    m_pUnk174 = ANTWorldEntity::FindEntity(s_strDutchmansShip.m_oString);
}

void AActorFlyingDutchmanShip::UpdateAttachments()
{
    if (IsVisible() == 0)
        return;

    TMatrix44 mTransform;

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->GetBoneMatrix(m_iUnk150, mTransform);
    }
    mTransform.RotateY2(lbl_801984C8);
    m_pUnk174->SetMatrix(mTransform);

    {
        TRef<AModelInstance> oModel(m_pUnk170->GetModelRef());
        oModel->SetMatrix(mTransform);
    }

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->GetBoneMatrix(m_iUnk158, mTransform);
    }
    mTransform.RotateX2(-lbl_801984CC);
    mTransform.RotateY2(lbl_801984C8);
    m_pUnk168->SetMatrix(mTransform);

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->GetBoneMatrix(m_iUnk154, mTransform);
    }
    mTransform.RotateX2(-lbl_801984CC);
    mTransform.RotateY2(lbl_801984C8);

    {
        TRef<AModelInstance> oModel(m_pUnk16C->GetModelRef());
        oModel->SetMatrix(mTransform);
    }
}

void AActorFlyingDutchmanShip::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    m_pUnk16C->Update(a_fDeltaTime);
    m_pUnk170->Update(a_fDeltaTime);

    TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
    oModel->GetSkeletonInstance()->UpdateState();
}

TBOOL AActorFlyingDutchmanShip::SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    m_pUnk16C->SetVisible(a_iUnk1);
    m_pUnk170->SetVisible(a_iUnk1);
    return ANTWorldEntityAnimated::SetInSequence(a_iUnk1, a_pUnk2, a_iUnk3);
}

TBOOL AActorFlyingDutchmanShip::StartInstruction(TINT a_iUnk, void *a_pUnk)
{
    if (a_iUnk == 4)
        m_pUnk16C->PlayAnimation(s_strL6CS2.m_oString);
    return ANTWorldEntityAnimated::StartInstruction(a_iUnk, a_pUnk);
}

TPString8Static s_strDutchmanShipRig = "dutchmanShip_rig";
TPString8Static s_strDMAnchor = "DM_anchor";
TPString8Static s_strDutchmansShip = "Dutchmans_ship";
TPString8Static s_strFDutchman = "FDutchman";
TPString8Static s_strL6CS2 = "L6_CS2";
TPString8Static s_strSails = "SB_FDM_Sails";
