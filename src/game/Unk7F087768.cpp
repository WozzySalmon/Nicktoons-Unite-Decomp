// Unit 0x7F087768-0x7F087F70: the marker object that shows an animated
// model (include/game/TUnk7F087768.h).

#include <new>
// The original's .rodata is "bad_alloc", the error string, "" and
// TTextureFactory.h's two HAL names (as in game/Unk7F0882E4.cpp).
#include "toshi/TSkeleton.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F087768.h"
#include "game/AAnimatableObject.h"
#include "game/AApplication.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRef.h"

extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");
extern TPString8 lbl_80196E54 __asm__("lbl_80196E54");

TUnk7F087768::TUnk7F087768(TINT a_iKind, TPString8 a_oName, TFLOAT a_fUnk30)
    : TUnk7F0882E4(a_iKind)
{
    m_fUnk30 = a_fUnk30;
    CreateModel(a_oName);
}

TUnk7F087768::~TUnk7F087768()
{
    if (m_pUnk34) {
        TUnk80195678::ms_pSingleton->DestroyObject(m_pUnk34);
        m_pUnk34 = TNULL;
    }
}

void TUnk7F087768::CreateModel(TPString8 a_oName)
{
    TUnk80195678 *pManager = TUnk80195678::ms_pSingleton;
    void *pFound = pManager->FindType(&a_oName);
    if (pFound == TNULL) {
        const TCHAR *szName = a_oName.GetString8().m_pBuffer;
        m_pUnk34 = (AAnimatableObject *)pManager->CreateObjectFromModel(szName, 0, 0);
    } else {
        m_pUnk34 = (AAnimatableObject *)pManager->CreateObjectFromType(pFound, 0, 0);
    }
    m_pUnk34->SetVisible(0);
    m_pUnk34->GetModelRef()->SetFXBlendMode2();
    m_pUnk34->GetModelRef()->m_uiUnk14 |= 0x10;
    m_pUnk34->GetModelRef()->SetUnk50(TVector4(1.0f, 1.0f, 1.0f, 1.0f));
    CreateAnimation();
}

void TUnk7F087768::CreateAnimation()
{
    ANamedAnimationSet *pSet = m_pUnk34->m_oUnk18.GetNamedAnimationSet();
    m_pUnk38 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.m_iUnk10 = 1;
    m_pUnk38->Create(&lbl_80196E54, m_pUnk34->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pUnk38);
}

void TUnk7F087768::Reset()
{
    SetUnk18(0);
    TUnk7F0882E4::Reset();
}

void TUnk7F087768::UpdateModel()
{
    TRef<AModelInstance> oModel(m_pUnk34->GetModelRef());
    oModel->SetPosition(m_vPos);
    TFLOAT fScale = GetDistanceScale() * m_fUnk30;
    oModel->SetUnk20(TVector4(fScale, fScale, fScale, 1.0f));
    {
        TRef<AModelInstance> oModel2(m_pUnk34->GetModelRef());
        oModel2->SetOpacity(m_fUnk10);
    }
    oModel->UpdateBillboard();
}

void TUnk7F087768::SetUnk18(TINT a_iUnk)
{
    m_pUnk34->SetVisible(a_iUnk);
    if (a_iUnk == 1)
        m_pUnk34->PlayAnimation(lbl_80196E54);
    else
        m_pUnk34->KillAllAnimations();
    m_iUnk18 = a_iUnk;
}
