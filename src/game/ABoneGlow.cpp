// Unit 0x7F14746C-0x7F14777C: the small model helper ABoneGlow
// (include/game/ABoneGlow.h) that APickupMega's orbiting models use.
// Its .rodata starts with the "bad_alloc" at 0x8007EB00.

#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/ABoneGlow.h"

ABoneGlow::ABoneGlow() { m_refModel = TNULL; }

ABoneGlow::~ABoneGlow()
{
    AModelInstance *pModel = m_refModel;
    if (pModel) {
        m_refModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void ABoneGlow::CreateGlow(const TString8 &a_rName, AStaticMesh *a_pModel, TINT a_iBone, TFLOAT a_fPhaseOffset)
{
    m_pModel = a_pModel;
    m_iBone = a_iBone;
    m_fPhaseOffset = a_fPhaseOffset;
    m_refModel = AModelManager::ms_pSingleton->CreateInstance(a_rName);
    m_refModel->SetVisible(1);
    m_refModel->SetBlendModeAlpha();
    m_refModel->SetFXMaterialFlag(1);
    FollowBone();
}

void ABoneGlow::FollowBone()
{
    TMatrix44 oMatrix;
    m_pModel->GetBoneMatrix(m_iBone, oMatrix);
    m_refModel->SetMatrix(oMatrix);
}

void ABoneGlow::SetVisible(TINT a_iShow)
{
    m_refModel->SetVisible(a_iShow);
}

void ABoneGlow::UpdateGlow(TFLOAT a_fUnk)
{
    FollowBone();
    TFLOAT fValue = a_fUnk + m_fPhaseOffset;
    if (fValue > 2.0f)
        fValue -= 2.0f;
    TFLOAT fScale;
    if (fValue < 1.0f)
        fScale = (1.0f - fValue) * 0.85f + 0.15f;
    else
        fScale = (fValue - 1.0f) * 0.85f + 0.15f;
    m_refModel->SetOpacity(fScale);
}
