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
extern TPString8 g_strUnk80196E60 __asm__("lbl_80196E60");
// The colour the pickup's constructor passes to APickupSphere. It is
// initialised after the TClass (the definition follows TDEFINE_CLASS).
extern TVector4 g_vUnk8012A970;

TDEFINE_CLASS(APickupLife, APickupSphere, 0x10000, 16);

TVector4 g_vUnk8012A970(0.52f, 0.96f, 0.0f, 1.0f);

APickupLife::APickupLife()
    : APickupSphere(0x82, TString8("LifePickUp"), TString8("LifePickUpGlow"),
                    TString8(""),
                    g_vUnk8012A970, 1.75f, 0.0f, 0.02f,
                    0.5f, 0.0f, 0.0f, 0.0f, 0.0f)
{
    m_fGlow = 1.0f;
    m_pUnk240 = TNULL;
    m_pAnimation = TNULL;
    m_oUnkD0.m_pModelInstance->m_iFlags = (TUINT8)(m_oUnkD0.m_pModelInstance->m_iFlags | 0x10);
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
    if (m_pUnk240 != TNULL) {
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pUnk240);
        m_pUnk240 = TNULL;
    }
}

void APickupLife::Activate()
{
    APickupSphere::Activate();
    m_fGlow = 1.0f;
    m_pUnk240->SetVisible(1);
    m_pUnk240->PlayAnimation(g_strUnk80196E60);
    m_pUnk240->GetModelRef()->SetBlendModeAlpha();
    m_pUnk240->GetModelRef()->m_iFlags |= 0x10;
}

void APickupLife::Deactivate()
{
    APickupSphere::Deactivate();
}

void APickupLife::SetPickupFrozen(TINT a_iUnk)
{
    APickupSphere::SetPickupFrozen(a_iUnk);
    TBOOL bFlag = TFALSE;
    if (m_iUnk130 != 4 && m_iUnk130 != 1)
        bFlag = TTRUE;
    if (bFlag)
        m_pUnk240->SetVisible(a_iUnk ^ 1);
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
        m_pUnk240 = (AAnimatableObject *)pManager->CreateObjectFromModel(a_rName.m_pBuffer, 0, 0);
    else
        m_pUnk240 = (AAnimatableObject *)pManager->CreateObjectFromType(pFound, 0, 0);

    m_pUnk240->GetModelRef()->SetBlendModeAlpha();
    m_pUnk240->GetModelRef()->m_iFlags |= 0x10;
    CreateAnimations();
    m_pUnk240->SetVisible(0);
    m_pUnk240->PlayAnimation(g_strUnk80196E60);
    m_pUnk240->GetModelRef()->m_iFlags |= 0x10;
}

void APickupLife::CreateAnimations()
{
    ANamedAnimationSet *pAnim = m_pUnk240->m_oUnk18.GetNamedAnimationSet();
    m_pAnimation = new ANamedAnimation(&lbl_80197624);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pAnimation->Create(&g_strUnk80196E60, m_pUnk240->GetModelRef()->GetSkeleton(), oVec);
    pAnim->AddAnimation(m_pAnimation);
}

void APickupLife::SetPosition(const TVector4 &a_rcPosition)
{
    APickupSphere::SetPosition(a_rcPosition);
    TVector4 vPos = m_vTranslation;
    m_pUnk240->SetVisible(1);
    m_pUnk240->GetModelRef()->SetPositionAndDirection(vPos, TVector4::VEC_POSX);
}

void APickupLife::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnk158 == 0) {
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
    if (m_pUnk240 != TNULL) {
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pUnk240);
        m_pUnk240 = TNULL;
    }
    APickupSphere::OnCollected();
}

void APickupLife::PreRenderUpdate()
{
    if (m_pUnk240 != TNULL)
        m_pUnk240->GetModelRef()->UpdateBillboard();
    APickupSphere::PreRenderUpdate();
}

// Inline: the original emits it after the static initialiser.
inline TINT APickupLife::GetAmount() { return 1; }
