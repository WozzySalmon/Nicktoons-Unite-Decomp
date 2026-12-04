// Unit 0x7F0CD640-0x7F0CDF68: ASyndicateGruntW
// (include/game/ASyndicateGruntW.h).

#include <new>
// No code here uses the message, but the original's .rodata starts with
// "bad_alloc" and TRenderName.h's string (checked byte for byte).
#include "toshi/TRenderName.h"
#include "toshi/TMatrix44.h"
#include "game/AAnimatableObject.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ASyndicateGruntW.h"
#include "game/TUnk80195B7C.h"


TDEFINE_CLASS(ASyndicateGruntW, ASyndicateGrunt, 0x10000, 16);

ASyndicateGruntW::ASyndicateGruntW(TINT a_iUnk)
    : ASyndicateGrunt(1, a_iUnk)
{
    TUnk7F05EF50 *pManager = lbl_801958A0;
    // ANTCharEntity's 0x17C/0x180 are at 0x18C/0x190 in AEnemy's entity.
    m_iUnk180 = m_iUnk17C = g_pUnk80195B7C->m_pUnk0->m_iUnkC;
    {
        TString8 oName("gruntwhlmt", TNULL);
        m_pModel430 = pManager->Unk7F05F25C(oName);
    }
    m_pModel430->Unk7F05C010(0);
    m_pModel430->Unk7F05C808();
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        TString8 oBone("c_spine1", TNULL);
        m_iBone434 = oModel->Unk7F05C1C0(oBone);
    }
}

ASyndicateGruntW::~ASyndicateGruntW()
{
    AModelInstance *pModel = m_pModel430.Get();
    m_pModel430 = TNULL;
    if (pModel)
        lbl_801958A0->Unk7F05F410(pModel);
}

void ASyndicateGruntW::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ASyndicateGrunt::Unk7F082B5C(a_fDeltaTime);
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        oModel->Unk7F05C25C(m_iBone434, oMatrix);
    }
    m_pModel430->Unk7F05BBDC(oMatrix);
}

void ASyndicateGruntW::Unk7F083C50()
{
    ANTCharEntity::Unk7F083C50();
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        oModel->Unk7F05C25C(m_iBone434, oMatrix);
    }
    m_pModel430->Unk7F05BBDC(oMatrix);
}

void ASyndicateGruntW::Unk7F08461C(TINT a_iUnk)
{
    m_pModel430->Unk7F05C010(a_iUnk);
    ANTWorldEntityAnimated::Unk7F08461C(a_iUnk);
}

void ASyndicateGruntW::Unk7F0C091C(TFLOAT a_fUnk)
{
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        oModel->Unk7F05C5A0(0.0f);
    }
    m_pModel430->Unk7F05C5A0(0.0f);
}

void ASyndicateGruntW::Unk7F0BCCC0(TINT a_iUnk)
{
    ASyndicateGrunt::Unk7F0BCCC0(a_iUnk);
    ANTWorldEntityAnimated::Unk7F08461C(0);
}

void ASyndicateGruntW::Unk7F07A364(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::Unk7F07A364(a_fDeltaTime);
    TFLOAT fUnk = m_fUnk240;
    AModelInstance *pModel = m_pModel430;
    pModel->m_vUnk20.Set(fUnk, fUnk, fUnk, 1.0f);
}
