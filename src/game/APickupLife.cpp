// Unit 0x7F1448EC-0x7F14562C (was game/Unk7F1448EC.cpp):
// APickupLife (include/game/APickupLife.h), an extra-life pickup.

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR] ..." string after
// "bad_alloc": a header this unit includes has that inline function.
#include "toshi/TRenderName.h"
#include "game/APickupLife.h"
#include "toshi/TStringManager.h"
#include "toshi/TMath.h"
#include "toshi/TPString8.h"
#include "toshi/TModel.h"

TINT GetRandomInt(TINT a_iMin, TINT a_iMax); // game/ARandomHelpers.cpp
// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strAnimLoop __asm__("g_strAnimLoop");
// The colour the pickup's constructor passes to APickupSphere. It is
// initialised after the TClass (the definition follows TDEFINE_CLASS).
extern TVector4 g_vLifePickupColour;

TDEFINE_CLASS(APickupLife, APickupSphere, 0x10000, 16);

TVector4 g_vLifePickupColour(0.52f, 0.96f, 0.0f, 1.0f);

APickupLife::APickupLife()
    : APickupSphere(0x82, TString8("LifePickUp"), TString8("LifePickUpGlow"),
                    TString8(""),
                    g_vLifePickupColour, 1.75f, 0.0f, 0.02f,
                    0.5f, 0.0f, 0.0f, 0.0f, 0.0f)
{
    m_fGlow = 1.0f;
    m_pAnimatable = TNULL;
    m_pAnimation = TNULL;
    m_oStaticMesh.m_pModelInstance->m_iFlags = (TUINT8)(m_oStaticMesh.m_pModelInstance->m_iFlags | 0x10);
    SetRippleFade(0.78f);
    SetMeshFade(0.0f);
    {
        TString8 strName("LifePickUp");
        CreateModel(strName);
    }
    m_uiCue = 0xB;
}

APickupLife::~APickupLife()
{
    if (m_pAnimatable != TNULL) {
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pAnimatable);
        m_pAnimatable = TNULL;
    }
}

void APickupLife::Activate()
{
    APickupSphere::Activate();
    m_fGlow = 1.0f;
    m_pAnimatable->SetVisible(1);
    m_pAnimatable->PlayAnimation(g_strAnimLoop);
    m_pAnimatable->GetModelRef()->SetBlendModeAlpha();
    m_pAnimatable->GetModelRef()->m_iFlags |= 0x10;
}

void APickupLife::Deactivate()
{
    APickupSphere::Deactivate();
}

void APickupLife::SetPickupFrozen(TINT a_iUnk)
{
    APickupSphere::SetPickupFrozen(a_iUnk);
    TBOOL bFlag = TFALSE;
    if (m_iPickupState != 4 && m_iPickupState != 1)
        bFlag = TTRUE;
    if (bFlag)
        m_pAnimatable->SetVisible(a_iUnk ^ 1);
}

void APickupLife::CreateModel(const TString8 &a_rName)
{
    AAnimatableObjectManagerView *pManager = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound;
    {
        TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), a_rName.m_pBuffer, 0);
        pFound = pManager->FindType(&strName);
    }
    if (pFound == TNULL)
        m_pAnimatable = (AAnimatableObject *)pManager->CreateObjectFromModel(a_rName.m_pBuffer, 0, 0);
    else
        m_pAnimatable = (AAnimatableObject *)pManager->CreateObjectFromType(pFound, 0, 0);

    m_pAnimatable->GetModelRef()->SetBlendModeAlpha();
    m_pAnimatable->GetModelRef()->m_iFlags |= 0x10;
    CreateAnimations();
    m_pAnimatable->SetVisible(0);
    m_pAnimatable->PlayAnimation(g_strAnimLoop);
    m_pAnimatable->GetModelRef()->m_iFlags |= 0x10;
}

void APickupLife::CreateAnimations()
{
    ANamedAnimationSet *pAnim = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
    m_pAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pAnimation->Create(&g_strAnimLoop, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pAnim->AddAnimation(m_pAnimation);
}

void APickupLife::SetPosition(const TVector4 &a_rcPosition)
{
    APickupSphere::SetPosition(a_rcPosition);
    TVector4 vPos = m_vTranslation;
    m_pAnimatable->SetVisible(1);
    m_pAnimatable->GetModelRef()->SetPositionAndDirection(vPos, TVector4::VEC_POSX);
}

void APickupLife::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iFrozen == 0) {
        TINT iFlag = m_ucEntityBits & 0x10;
        if (iFlag == 0)
            return;
        if (GetRandomInt(0, 2) == 0)
            m_fGlow -= a_fDeltaTime * 0.5f;
        else
            m_fGlow += a_fDeltaTime * 0.5f;
        TMath::Clip(m_fGlow, 1.0f, 1.5f);
        (*(AModelInstance **)&m_aModels)->m_vScale.Set(m_fGlow, m_fGlow, m_fGlow, 1.0f);
        APickupSphere::Tick(a_fDeltaTime);
    }
}

void APickupLife::OnCollected()
{
    if (m_pAnimatable != TNULL) {
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pAnimatable);
        m_pAnimatable = TNULL;
    }
    APickupSphere::OnCollected();
}

void APickupLife::PreRenderUpdate()
{
    if (m_pAnimatable != TNULL)
        m_pAnimatable->GetModelRef()->UpdateBillboard();
    APickupSphere::PreRenderUpdate();
}

// Inline: the original emits it after the static initialiser.
inline TINT APickupLife::GetAmount() { return 1; }
