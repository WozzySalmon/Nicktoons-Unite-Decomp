// Unit 0x7F229810-0x7F229A0C: TUnk7F229810.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F229810.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"

// --- "bone_ribbon_particles" --------------------------------------------------

TUnk7F229810::TUnk7F229810()
{
    m_pModel = TNULL;
    m_iBone = -1;
}

TUnk7F229810::~TUnk7F229810() {}

void TUnk7F229810::InitParticles()
{
    m_pModel = TNULL;
    m_iBone = -1;
    TUnk7F229A0C::InitParticles();
}

void TUnk7F229810::Reset()
{
    m_pModel = TNULL;
    m_iBone = -1;
    TUnk7F229A0C::Reset();
}

void TUnk7F229810::SetBone(AModelInstance *a_pModel, TINT a_iBone)
{
    m_pModel = a_pModel;
    m_iBone = a_iBone;
}

// Moves the ribbon's head to the bone, pointing along the bone's z axis.
TBOOL TUnk7F229810::Update(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_pModel->GetBoneMatrix(m_iBone, oMatrix);
    m_vUnk10 = *(TVector4 *)&oMatrix.m_f41;
    m_vDirection = *(TVector4 *)&oMatrix.m_f31;
    return TUnk7F229A0C::Update(a_fDeltaTime);
}
