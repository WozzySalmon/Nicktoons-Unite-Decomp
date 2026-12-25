// Unit 0x7F193E84-0x7F19421C (was game/AWeaponGhostPhaseable.cpp): AWeaponGhostPhaseable
// (include/game/AWeaponGhostPhaseable.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc" (TRenderName.h's message, then the two HAL names), so the file
// includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponGhostPhaseable.h"
#include "game/APhaseFunctor.h"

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
    AModelManager *pManager = AModelManager::ms_pSingleton;
    m_iCollisionMask = 0x41;
    {
        TString8 oName(a_rModelName.GetString8().m_pBuffer, 0);
        m_pWeaponModel = pManager->CreateInstance(oName);
    }
    m_pWeaponModel->SetPhase1();
    m_pWeaponModel->m_iFlags &= ~8;
    m_pWeaponModel->SetBlendModeAlpha();
    m_pWeaponModel->SetVisible(1);
    m_pRayCallback = new APhaseFunctor();
}

AWeaponGhostPhaseable::~AWeaponGhostPhaseable()
{
    AModelInstance *pModel = m_pWeaponModel;
    m_pWeaponModel = TNULL;
    AModelManager::ms_pSingleton->DestroyInstance(pModel);
    if (m_pRayCallback)
        delete m_pRayCallback;
}

void AWeaponGhostPhaseable::Update(TFLOAT a_fDeltaTime)
{
}

void AWeaponGhostPhaseable::SetGhostly(TBOOL a_bGhostly)
{
    m_bGhostly = a_bGhostly;
    if (m_bGhostly == TFALSE) {
        TINT iUnk14 = 0x41;
        AModelInstance *pModel = m_pWeaponModel;
        pModel->m_iFlags &= ~8;
        m_pRayCallback->m_iPhasedOut = a_bGhostly;
        m_iCollisionMask = iUnk14;
    }
    else {
        TINT iValue = 1;
        TINT iUnk14 = 0x10;
        AModelInstance *pModel = m_pWeaponModel;
        pModel->m_iFlags |= 8;
        m_pRayCallback->m_iPhasedOut = iValue;
        m_iCollisionMask = iUnk14;
    }
}
