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
extern TUnk7F023748 lbl_800E8B40;

TDEFINE_CLASS(AActorFlyingDutchmanShip, ANTWorldEntityAnimated, 0x10000, 16);

// Holds the animation set alive while its animation is removed.
static inline void StopAnimation(ANamedAnimationSet *a_pSet, TUnk7F022F6C *a_pAnimation)
{
    TRef<ANamedAnimationSet> oSet(a_pSet);
    oSet->Unk7F023B6C(a_pAnimation);
}

// A wrapper with the bone name as a literal; the model call is fn_7F05C1C0.
static inline TINT Unk7F05C1C0(AModelInstance *a_pModel, const TCHAR *a_szName)
{
    TString8 sName(a_szName);
    return a_pModel->Unk7F05C1C0(sName);
}

AActorFlyingDutchmanShip::AActorFlyingDutchmanShip()
    : ANTWorldEntityAnimated(s_strDutchmanShipRig.m_oString)
{
    m_strUnk8 = "dutchman_ship";

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iUnk150 = Unk7F05C1C0(oModel.Get(), "ch_ship");
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iUnk154 = Unk7F05C1C0(oModel.Get(), "locator_anchor");
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iUnk158 = Unk7F05C1C0(oModel.Get(), "locator01");
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iUnk15C = Unk7F05C1C0(oModel.Get(), "locator02");
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iUnk160 = Unk7F05C1C0(oModel.Get(), "locator03");
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iUnk164 = Unk7F05C1C0(oModel.Get(), "locator04");
    }

    void *pFound = TUnk80195678::ms_pSingleton->Unk7F021938(&s_strDMAnchor.m_oString);
    if (pFound == TNULL) {
        const TCHAR *szName = s_strDMAnchor.m_oString.GetString8().m_pBuffer;
        m_pUnk16C = (AAnimatableObject *)TUnk80195678::ms_pSingleton->Unk7F021524(szName, 0, 0);
    } else {
        m_pUnk16C = (AAnimatableObject *)TUnk80195678::ms_pSingleton->Unk7F02149C(pFound, 0, 0);
    }

    m_pUnk178 = new TUnk7F022F6C(&lbl_80197624);

    {
        TRef<ANamedAnimationSet> oSet(m_pUnk16C->m_oUnk18.m_pNamedAnimationSet);
        oSet->Unk7F023B6C(m_pUnk178);
    }

    pFound = TUnk80195678::ms_pSingleton->Unk7F021938(&s_strSails.m_oString);
    if (pFound == TNULL) {
        const TCHAR *szName = s_strSails.m_oString.GetString8().m_pBuffer;
        m_pUnk170 = (AAnimatableObject *)TUnk80195678::ms_pSingleton->Unk7F021524(szName, 0, 0);
    } else {
        m_pUnk170 = (AAnimatableObject *)TUnk80195678::ms_pSingleton->Unk7F02149C(pFound, 0, 0);
    }

    {
        TRef<AModelInstance> oModel(m_pUnk16C->GetModelRef());
        m_pUnk178->Unk7F02322C(&s_strL6CS2.m_oString, oModel->Unk7F05BBAC(), lbl_800E8B40);
    }

    {
        TRef<ANamedAnimationSet> oSet(m_pUnk16C->m_oUnk18.m_pNamedAnimationSet);
        oSet->Unk7F023B34(m_pUnk178);
    }

    m_pUnk16C->Unk7F021188(0);
    m_pUnk170->Unk7F021188(0);

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05D948(&ANTWorldEntity::Unk7F083E9C, this);
    }

    m_pUnk168 = ANTWorldEntity::Unk7F0835F0(s_strFDutchman.m_oString);
    m_pUnk174 = ANTWorldEntity::Unk7F0835F0(s_strDutchmansShip.m_oString);
    Unk7F08461C(0);
}

AActorFlyingDutchmanShip::~AActorFlyingDutchmanShip()
{
    if (m_pUnk16C) {
        StopAnimation(m_pUnk16C->m_oUnk18.m_pNamedAnimationSet, m_pUnk178);
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pUnk16C);
    }
    if (m_pUnk170)
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pUnk170);
    if (m_pUnk178)
        delete m_pUnk178;
}

void AActorFlyingDutchmanShip::Unk7F084654()
{
    m_pUnk168 = ANTWorldEntity::Unk7F0835F0(s_strFDutchman.m_oString);
    m_pUnk174 = ANTWorldEntity::Unk7F0835F0(s_strDutchmansShip.m_oString);
}

void AActorFlyingDutchmanShip::Unk7F084708()
{
    if (Unk7F084614() == 0)
        return;

    TMatrix44 mTransform;

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C25C(m_iUnk150, mTransform);
    }
    mTransform.Unk7F2932B8(lbl_801984C8);
    m_pUnk174->Unk7F083FF4(mTransform);

    {
        TRef<AModelInstance> oModel(m_pUnk170->GetModelRef());
        oModel->Unk7F05BBDC(mTransform);
    }

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C25C(m_iUnk158, mTransform);
    }
    mTransform.Unk7F293218(-lbl_801984CC);
    mTransform.Unk7F2932B8(lbl_801984C8);
    m_pUnk168->Unk7F083FF4(mTransform);

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C25C(m_iUnk154, mTransform);
    }
    mTransform.Unk7F293218(-lbl_801984CC);
    mTransform.Unk7F2932B8(lbl_801984C8);

    {
        TRef<AModelInstance> oModel(m_pUnk16C->GetModelRef());
        oModel->Unk7F05BBDC(mTransform);
    }
}

void AActorFlyingDutchmanShip::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
    m_pUnk16C->Unk7F0206E8(a_fDeltaTime);
    m_pUnk170->Unk7F0206E8(a_fDeltaTime);

    TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
    oModel->Unk7F05BBC0()->UpdateState();
}

void AActorFlyingDutchmanShip::Unk5(TINT a_iUnk, void *a_pUnk)
{
    if (a_iUnk == 4)
        m_pUnk16C->PlayAnimation(s_strL6CS2.m_oString);
    ANTWorldEntityAnimated::Unk5(a_iUnk, a_pUnk);
}

TBOOL AActorFlyingDutchmanShip::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    m_pUnk16C->Unk7F021188(a_iUnk1);
    m_pUnk170->Unk7F021188(a_iUnk1);
    return ANTWorldEntityAnimated::Unk6(a_iUnk1, a_pUnk2, a_iUnk3);
}

TPString8Static s_strDutchmanShipRig = "dutchmanShip_rig";
TPString8Static s_strDMAnchor = "DM_anchor";
TPString8Static s_strDutchmansShip = "Dutchmans_ship";
TPString8Static s_strFDutchman = "FDutchman";
TPString8Static s_strL6CS2 = "L6_CS2";
TPString8Static s_strSails = "SB_FDM_Sails";
