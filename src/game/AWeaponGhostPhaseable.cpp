// Unit 0x7F193E84-0x7F19421C (was game/Unk7F193E84.cpp): AWeaponGhostPhaseable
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
    m_iUnk14 = 0x41;
    {
        TString8 oName(a_rModelName.GetString8().m_pBuffer, 0);
        m_pWeaponModel = pManager->CreateInstance(oName);
    }
    m_pWeaponModel->SetPhase1();
    m_pWeaponModel->m_iFlags &= ~8;
    m_pWeaponModel->SetBlendModeAlpha();
    m_pWeaponModel->SetVisible(1);
    m_pUnk18 = new TUnk7F069724();
}

AWeaponGhostPhaseable::~AWeaponGhostPhaseable()
{
    AModelInstance *pModel = m_pWeaponModel;
    m_pWeaponModel = TNULL;
    g_pModelManager->DestroyInstance(pModel);
    if (m_pUnk18)
        delete (TUnk7F069724 *)m_pUnk18;
}

void AWeaponGhostPhaseable::Update(TFLOAT a_fDeltaTime)
{
}

void AWeaponGhostPhaseable::SetGhostly(TBOOL a_bUnk)
{
    m_bUnk10 = a_bUnk;
    if (m_bUnk10 == TFALSE) {
        TINT iUnk14 = 0x41;
        AModelInstance *pModel = m_pWeaponModel;
        pModel->m_iFlags &= ~8;
        ((TUnk7F069724 *)m_pUnk18)->m_iUnk04 = a_bUnk;
        m_iUnk14 = iUnk14;
    }
    else {
        TINT iValue = 1;
        TINT iUnk14 = 0x10;
        AModelInstance *pModel = m_pWeaponModel;
        pModel->m_iFlags |= 8;
        ((TUnk7F069724 *)m_pUnk18)->m_iUnk04 = iValue;
        m_iUnk14 = iUnk14;
    }
}
