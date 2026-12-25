// Unit 0x7F087768-0x7F087F70: the marker object that shows an animated
// model (include/game/AModelMarker.h).

#include <new>
// The original's .rodata is "bad_alloc", the error string, "" and
// TTextureFactory.h's two HAL names (as in game/ATargetMarker.cpp).
#include "toshi/TSkeleton.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/AModelMarker.h"
#include "game/AAnimatableObject.h"
#include "game/AApplication.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRef.h"

extern T2GlobalAllocator g_oGlobalAllocator __asm__("g_oGlobalAllocator");
extern TPString8 g_strAnimDefault __asm__("g_strAnimDefault");

AModelMarker::AModelMarker(TINT a_iKind, TPString8 a_oName, TFLOAT a_fUnk30)
    : ATargetMarker(a_iKind)
{
    m_fSizeFactor = a_fUnk30;
    CreateModel(a_oName);
}

AModelMarker::~AModelMarker()
{
    if (m_pAnimatable) {
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pAnimatable);
        m_pAnimatable = TNULL;
    }
}

void AModelMarker::CreateModel(TPString8 a_oName)
{
    AAnimatableObjectManagerView *pManager = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pManager->FindType(&a_oName);
    if (pFound == TNULL) {
        const TCHAR *szName = a_oName.GetString8().m_pBuffer;
        m_pAnimatable = (AAnimatableObject *)pManager->CreateObjectFromModel(szName, 0, 0);
    } else {
        m_pAnimatable = (AAnimatableObject *)pManager->CreateObjectFromType(pFound, 0, 0);
    }
    m_pAnimatable->SetVisible(0);
    m_pAnimatable->GetModelRef()->SetFXBlendMode2();
    m_pAnimatable->GetModelRef()->m_iFlags |= 0x10;
    m_pAnimatable->GetModelRef()->SetUnk50(TVector4(1.0f, 1.0f, 1.0f, 1.0f));
    CreateAnimation();
}

void AModelMarker::CreateAnimation()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
    m_pDefaultAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pDefaultAnimation->Create(&g_strAnimDefault, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pDefaultAnimation);
}

void AModelMarker::Reset()
{
    SetUnk18(0);
    ATargetMarker::Reset();
}

void AModelMarker::UpdateModel()
{
    TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
    oModel->SetPosition(m_vPos);
    TFLOAT fScale = GetDistanceScale() * m_fSizeFactor;
    oModel->SetScale(TVector4(fScale, fScale, fScale, 1.0f));
    {
        TRef<AModelInstance> oModel2(m_pAnimatable->GetModelRef());
        oModel2->SetOpacity(m_fOpacity);
    }
    oModel->UpdateBillboard();
}

void AModelMarker::SetUnk18(TINT a_iUnk)
{
    m_pAnimatable->SetVisible(a_iUnk);
    if (a_iUnk == 1)
        m_pAnimatable->PlayAnimation(g_strAnimDefault);
    else
        m_pAnimatable->KillAllAnimations();
    m_iUnk18 = a_iUnk;
}
