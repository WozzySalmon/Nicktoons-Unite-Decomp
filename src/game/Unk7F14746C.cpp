// Unit 0x7F14746C-0x7F14777C: the small model helper TUnk7F14746C
// (include/game/TUnk7F14746C.h) that APickupMega's orbiting models use.
// Its .rodata starts with the "bad_alloc" at 0x8007EB00.

#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/TUnk7F14746C.h"

TUnk7F14746C::TUnk7F14746C() { m_refModel = TNULL; }

TUnk7F14746C::~TUnk7F14746C()
{
    AModelInstance *pModel = m_refModel;
    if (pModel) {
        m_refModel = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
}

void TUnk7F14746C::CreateGlow(const TString8 &a_rName, TUnk7F059C10 *a_pUnk, TINT a_iBone, TFLOAT a_fUnk)
{
    m_pUnk04 = a_pUnk;
    m_iUnk08 = a_iBone;
    m_fUnk0C = a_fUnk;
    m_refModel = lbl_801958A0->CreateInstance(a_rName);
    m_refModel->SetVisible(1);
    m_refModel->SetBlendModeAlpha();
    m_refModel->SetFXMaterialFlag(1);
    FollowBone();
}

void TUnk7F14746C::FollowBone()
{
    TMatrix44 oMatrix;
    m_pUnk04->GetBoneMatrix(m_iUnk08, oMatrix);
    m_refModel->SetMatrix(oMatrix);
}

void TUnk7F14746C::SetVisible(TINT a_iShow)
{
    m_refModel->SetVisible(a_iShow);
}

void TUnk7F14746C::UpdateGlow(TFLOAT a_fUnk)
{
    FollowBone();
    TFLOAT fValue = a_fUnk + m_fUnk0C;
    if (fValue > 2.0f)
        fValue -= 2.0f;
    TFLOAT fScale;
    if (fValue < 1.0f)
        fScale = (1.0f - fValue) * 0.85f + 0.15f;
    else
        fScale = (fValue - 1.0f) * 0.85f + 0.15f;
    m_refModel->SetOpacity(fScale);
}
