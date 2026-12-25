// Unit 0x7F193E84-0x7F19421C (was game/AWeaponGhostPhaseable.cpp): AWeaponGhostPhaseable
// (include/game/AWeaponGhostPhaseable.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc" (TRenderName.h's message, then the two HAL names), so the file
// includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponGhostPhaseable.h"

// A -1.0f follows those strings, before the vtable, and no code uses it: a
// constant of a function that was emitted, then removed by the linker
// (TSTRIPPED, include/toshi/Defines.h). This stand-in gives it; what the
// function was is unknown.
static TSTRIPPED TFLOAT AWeaponGhostPhaseable_StrippedConstant()
{
    return -1.0f;
}

TDEFINE_CLASS_NORUNTIME(AWeaponGhostPhaseable, AWeapon, 0x10000, 1);

AWeaponGhostPhaseable::AWeaponGhostPhaseable(const TPString8 &a_rModelName)
{
    AModelManager *pManager = g_pModelManager;
    m_iCollisionMask = 0x41;
    {
        TString8 oName(a_rModelName.GetString8().m_pBuffer, 0);
        m_pWeaponModel = pManager->CreateInstance(oName);
    }
    m_pWeaponModel->SetPhase1();
    m_pWeaponModel->m_iFlags &= ~8;
    m_pWeaponModel->SetBlendModeAlpha();
    m_pWeaponModel->SetVisible(1);
    m_pRayCallback = new ATeamFunctorView();
}

AWeaponGhostPhaseable::~AWeaponGhostPhaseable()
{
    AModelInstance *pModel = m_pWeaponModel;
    m_pWeaponModel = TNULL;
    g_pModelManager->DestroyInstance(pModel);
    if (m_pRayCallback)
        delete (ATeamFunctorView *)m_pRayCallback;
}

void AWeaponGhostPhaseable::Update(TFLOAT a_fDeltaTime)
{
}

void AWeaponGhostPhaseable::SetGhostly(TBOOL a_bUnk)
{
    m_bGhostly = a_bUnk;
    if (m_bGhostly == TFALSE) {
        TINT iUnk14 = 0x41;
        AModelInstance *pModel = m_pWeaponModel;
        pModel->m_iFlags &= ~8;
        ((ATeamFunctorView *)m_pRayCallback)->m_iGhostly = a_bUnk;
        m_iCollisionMask = iUnk14;
    }
    else {
        TINT iValue = 1;
        TINT iUnk14 = 0x10;
        AModelInstance *pModel = m_pWeaponModel;
        pModel->m_iFlags |= 8;
        ((ATeamFunctorView *)m_pRayCallback)->m_iGhostly = iValue;
        m_iCollisionMask = iUnk14;
    }
}
