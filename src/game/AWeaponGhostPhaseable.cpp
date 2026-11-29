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
    TUnk7F05EF50 *pManager = lbl_801958A0;
    m_iUnk14 = 0x41;
    AModelInstance *pModel;
    {
        TString8 oName(a_rModelName.GetString8().m_pBuffer, 0);
        AModelInstance **ppModel = &m_pUnk04;
        pModel = pManager->Unk7F05F25C(oName);
        AModelInstance *pOld = *ppModel;
        if (pOld != pModel) {
            if (pOld) {
                if (pOld->m_iRefCount-- == 1)
                    delete (TUnk7F05D870Delete *)m_pUnk04;
            }
            *ppModel = pModel;
            if (pModel)
                pModel->m_iRefCount++;
        }
    }
    m_pUnk04->Unk7F05D870();
    {
        TINT iFlags = m_pUnk04->m_uiUnk14;
        iFlags &= ~8;
        m_pUnk04->m_uiUnk14 = (TUINT8)iFlags;
    }
    m_pUnk04->Unk7F05C808();
    m_pUnk04->Unk7F05C010(1);
    m_pUnk18 = new TUnk7F069724();
}

AWeaponGhostPhaseable::~AWeaponGhostPhaseable()
{
    AModelInstance *pNull = TNULL;
    AModelInstance **ppModel = &m_pUnk04;
    AModelInstance *pModel = *ppModel;
    if (pModel != pNull) {
        if (pModel->m_iRefCount-- == 1)
            delete (TUnk7F05D870Delete *)m_pUnk04;
        *ppModel = pNull;
        if (pNull)
            pNull->m_iRefCount++;
    }
    lbl_801958A0->Unk7F05F410(pModel);
    if (m_pUnk18)
        delete (TUnk7F069724 *)m_pUnk18;
}

void AWeaponGhostPhaseable::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
}

void AWeaponGhostPhaseable::Unk7F1940D4(TBOOL a_bUnk)
{
    m_bUnk10 = a_bUnk;
    if (m_bUnk10 == TFALSE) {
        TINT iUnk14 = 0x41;
        AModelInstance *pModel = m_pUnk04;
        TINT iFlags = pModel->m_uiUnk14;
        iFlags &= ~8;
        pModel->m_uiUnk14 = (TUINT8)iFlags;
        ((TUnk7F069724 *)m_pUnk18)->m_iUnk04 = a_bUnk;
        m_iUnk14 = iUnk14;
    }
    else {
        TINT iValue = 1;
        TINT iUnk14 = 0x10;
        AModelInstance *pModel = m_pUnk04;
        TINT iFlags = pModel->m_uiUnk14;
        iFlags |= 8;
        pModel->m_uiUnk14 = (TUINT8)iFlags;
        ((TUnk7F069724 *)m_pUnk18)->m_iUnk04 = iValue;
        m_iUnk14 = iUnk14;
    }
}
