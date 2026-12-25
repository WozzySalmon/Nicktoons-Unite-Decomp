// Unit 0x7F229810-0x7F229A0C: ABoneRibbonParticles.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ABoneRibbonParticles.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"
#include "game/AInterpRibbonParticlesInline.h"

inline TBOOL ABoneRibbonParticles::IsType(const TString8 &a_rName) { return a_rName.Compare("bone_ribbon_particles") == 0; }
inline AParticleSystemBase *ABoneRibbonParticles::Create() { return new ABoneRibbonParticles(); }
inline TINT ABoneRibbonParticles::GetType() { return 10; }

// --- "bone_ribbon_particles" --------------------------------------------------

ABoneRibbonParticles::ABoneRibbonParticles()
{
    m_pModel = TNULL;
    m_iBone = -1;
}

ABoneRibbonParticles::~ABoneRibbonParticles() {}

void ABoneRibbonParticles::InitParticles()
{
    m_pModel = TNULL;
    m_iBone = -1;
    AInterpRibbonParticles::InitParticles();
}

void ABoneRibbonParticles::Reset()
{
    m_pModel = TNULL;
    m_iBone = -1;
    AInterpRibbonParticles::Reset();
}

void ABoneRibbonParticles::SetBone(AModelInstance *a_pModel, TINT a_iBone)
{
    m_pModel = a_pModel;
    m_iBone = a_iBone;
}

// Moves the ribbon's head to the bone, pointing along the bone's z axis.
TBOOL ABoneRibbonParticles::Update(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_pModel->GetBoneMatrix(m_iBone, oMatrix);
    m_vEmitPosition = *(TVector4 *)&oMatrix.m_f41;
    m_vDirection = *(TVector4 *)&oMatrix.m_f31;
    return AInterpRibbonParticles::Update(a_fDeltaTime);
}
