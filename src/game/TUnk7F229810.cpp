// Unit 0x7F229810-0x7F229A0C: TUnk7F229810.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F229810.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"

inline void TUnk7F229F98::ClearState()
{
    m_uiUnk2 = 0;
    m_uiHead = 0;
    m_uiTail = 0;
    m_iUnk20 = 0;
    m_usUnk74 = 0;
    m_usUnk76 = 0;
    m_usFlags = 0;
    m_iUnk84 = 0;
}

// --- "bone_ribbon_particles" --------------------------------------------------

TUnk7F229810::TUnk7F229810()
{
    m_pModel = TNULL;
    m_iBone = -1;
}

TUnk7F229810::~TUnk7F229810() {}

void TUnk7F229810::Unk12()
{
    m_pModel = TNULL;
    m_iBone = -1;
    TUnk7F229A0C::Unk12();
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
TBOOL TUnk7F229810::Unk14(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_pModel->Unk7F05C25C(m_iBone, oMatrix);
    m_vUnk10 = *(TVector4 *)&oMatrix.m_f41;
    m_vDirection = *(TVector4 *)&oMatrix.m_f31;
    return TUnk7F229A0C::Unk14(a_fDeltaTime);
}
