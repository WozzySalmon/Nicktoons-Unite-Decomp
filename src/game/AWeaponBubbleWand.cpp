// Unit 0x7F18CDDC-0x7F18D698: AWeaponBubbleWand.

#include <new>
// The original's .rodata has TRenderName's message and the two texture HAL
// names between "bad_alloc" and the unit's own strings, as in
// game/AWeaponGhostPhaseable.cpp.
#include "toshi/TTextureFactory.h"
#include "game/AWeaponBubbleWand.h"
#include "toshi/TString8.h"

// The pooled-name global whose address fn_7F21D4E8 receives.
extern TPString8 lbl_80196E9C __asm__("lbl_80196E9C");

TDEFINE_CLASS(AWeaponBubbleWand, TObject, 0x10000, 4);

AWeaponBubbleWand::AWeaponBubbleWand()
{
    m_iUnk14 = 0;
    m_pUnk18 = TNULL;
    m_pUnk1C = TNULL;
    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 oName("bob_bubblewand", 0);
        m_pUnk04 = pManager->Unk7F05F25C(oName);
    }
    m_pUnk04->Unk7F05C010(0);
    m_pUnk04->Unk7F05D0AC();
    AModelInstance *pModel2 = m_pUnk04;
    {
        TString8 oNozzle("nozzle", 0);
        m_iUnk10 = pModel2->Unk7F05C16C(oNozzle);
    }
    new TUnk7F1277E8;
}

void AWeaponBubbleWand::Unk7F18D078(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x18C bytes.
}

void AWeaponBubbleWand::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    if (!m_pUnk1C)
        return;
    TMatrix44 oMatrix;
    m_pUnk04->Unk7F05C25C(m_iUnk10, oMatrix);
    TVector4 oTranslation(oMatrix.m_f41, oMatrix.m_f42,
                          oMatrix.m_f43, oMatrix.m_f44);
    oMatrix = static_cast<ANTWorldEntity *>(m_pEntity)->Unk7F083F24();
    oMatrix.m_f41 = oTranslation.x;
    oMatrix.m_f42 = oTranslation.y;
    oMatrix.m_f43 = oTranslation.z;
    oMatrix.m_f44 = oTranslation.w;
    APropBomb *pEntity = m_pUnk1C;
    TVector4 *pVec = pEntity->Unk7F084640();
    TVector4 oOut(0.0f, pVec->y, pVec->z, pVec->w);
    TMatrix44::TransformVector(oOut, oMatrix, oOut);
    pEntity->Unk7F084118(oOut);
}

void AWeaponBubbleWand::Unk7F18D39C()
{
    m_pUnk1C->Unk7F1253F8();
    m_pUnk1C = TNULL;
    Unk7F18B524(1, 1);
}

void AWeaponBubbleWand::Unk7F18B490(TBOOL a_bUnk)
{
    AWeapon::Unk7F18B490(a_bUnk);
    if (a_bUnk) {
        if (!m_pUnk18)
            m_pUnk18 = static_cast<AParticleSystemGeneric *>(TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                lbl_80196E9C, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 0));
    }
    else if (m_pUnk18) {
        m_pUnk18->Unk7F22CF48(0, 1);
        m_pUnk18 = TNULL;
    }
}

void AWeaponBubbleWand::Unk7F18D47C()
{
    m_pUnk04->Unk7F05BBDC(TMatrix44::IDENTITY);
    if (m_pUnk18) {
        m_pUnk18->Unk7F22CB78();
        TMatrix44 oMatrix;
        m_pUnk04->Unk7F05C25C(m_iUnk10, oMatrix);
        AParticleSystemGeneric *pEffect = m_pUnk18;
        pEffect->m_vUnk20 = TVector4(oMatrix.m_f41, oMatrix.m_f42,
                                     oMatrix.m_f43, oMatrix.m_f44);
    }
}

TBOOL AWeaponBubbleWand::Unk7F18D4F8(TVector4 &a_rOut)
{
    a_rOut.w = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk54;
    TVector4 oNegY = TVector4::VEC_NEGY;
    return TUnk801958E8::ms_pSingleton->Unk7F064424(
        &a_rOut,
        &TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk54,
        &oNegY,
        static_cast<ANTWorldEntity *>(m_pEntity)->m_pUnk20,
        TNULL, 0, 0xC1, 0x27) != TNULL;
}
