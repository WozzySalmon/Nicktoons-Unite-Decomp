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
    Unk7F087884(a_oName);
}

TUnk7F087768::~TUnk7F087768()
{
    if (m_pUnk34) {
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pUnk34);
        m_pUnk34 = TNULL;
    }
}

void TUnk7F087768::Unk7F087884(TPString8 a_oName)
{
    TUnk80195678 *pManager = TUnk80195678::ms_pSingleton;
    void *pFound = pManager->Unk7F021938(&a_oName);
    if (pFound == TNULL) {
        const TCHAR *szName = a_oName.GetString8().m_pBuffer;
        m_pUnk34 = (AAnimatableObject *)pManager->Unk7F021524(szName, 0, 0);
    } else {
        m_pUnk34 = (AAnimatableObject *)pManager->Unk7F02149C(pFound, 0, 0);
    }
    m_pUnk34->Unk7F021188(0);
    {
        TRef<AModelInstance> oModel(m_pUnk34->GetModelRef());
        oModel->Unk7F05C990();
    }
    {
        TRef<AModelInstance> oModel(m_pUnk34->GetModelRef());
        oModel->m_uiUnk14 |= 0x10;
    }
    {
        TRef<AModelInstance> oModel(m_pUnk34->GetModelRef());
        TVector4 vOne(1.0f, 1.0f, 1.0f, 1.0f);
        oModel->m_vUnk50 = vOne;
    }
    Unk7F087B70();
}

void TUnk7F087768::Unk7F087B70()
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oSet(m_pUnk34->m_oUnk18.m_pNamedAnimationSet);
        pSet = oSet.Get();
    }

    m_pUnk38 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_iUnk10 = 1;
    {
        TRef<AModelInstance> oModel(m_pUnk34->GetModelRef());
        m_pUnk38->Unk7F02322C(&lbl_80196E54, oModel->Unk7F05BBAC(), oVec);
    }
    pSet->Unk7F023B34(m_pUnk38);
}

void TUnk7F087768::Reset()
{
    SetUnk18(0);
    TUnk7F0882E4::Reset();
}

void TUnk7F087768::Unk8()
{
    TRef<AModelInstance> oModel(m_pUnk34->GetModelRef());
    oModel->Unk7F05BEC0(m_vPos);
    TFLOAT fScale = Unk7F0883A8() * m_fUnk30;
    oModel->m_vUnk20 = TVector4(fScale, fScale, fScale, 1.0f);
    {
        TRef<AModelInstance> oModel2(m_pUnk34->GetModelRef());
        oModel2->Unk7F05C5A0(m_fUnk10);
    }
    oModel->Unk7F05D8B4();
}

void TUnk7F087768::SetUnk18(TINT a_iUnk)
{
    m_pUnk34->Unk7F021188(a_iUnk);
    if (a_iUnk == 1)
        m_pUnk34->PlayAnimation(lbl_80196E54);
    else
        m_pUnk34->Unk7F0210AC();
    m_iUnk18 = a_iUnk;
}
