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
    // Blows a bubble bomb in front of the wand, unless the ground is too
    // close below it.
    TMatrix44 oMatrix;
    m_pUnk04->Unk7F05C25C(m_iUnk10, oMatrix);
    TVector4 vForward = static_cast<ANTWorldEntity *>(m_pEntity)->Unk7F084050();
    vForward.Normalise();
    vForward.w = 1.0f;
    vForward.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk50);
    TVector4 vPosition = oMatrix.GetTranslation() + vForward;
    vPosition.w = 1.0f;
    TVector4 vGround = vPosition;
    if (Unk7F18D4F8(vGround) == TFALSE) {
        APropBomb *pBomb = TUnk7F1277E8::ms_pSingleton->Unk7F12792C();
        if (pBomb) {
            pBomb->m_iUnk25C = (TINT)m_pEntity;
            pBomb->Unk7F127234(0);
            pBomb->Unk7F084118(vPosition);
            pBomb->Unk92(m_iUnk14);
            if (m_iUnk14 == 1)
                m_pUnk1C = pBomb;
            else
                Unk7F18B524(0, 1);
        }
    }
    m_iUnk14 = 0;
}

void AWeaponBubbleWand::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    if (!m_pUnk1C)
        return;
    // The bomb follows the nozzle, turned with the holder.
    TMatrix44 oMatrix;
    m_pUnk04->Unk7F05C25C(m_iUnk10, oMatrix);
    TVector4 vTranslation = oMatrix.GetTranslation();
    oMatrix = static_cast<ANTWorldEntity *>(m_pEntity)->Unk7F083F24();
    oMatrix.GetTranslation() = vTranslation;
    TVector4 vOffset = *m_pUnk1C->Unk7F084640();
    vOffset.x = 0.0f;
    TVector4 vPosition = vOffset;
    TMatrix44::TransformVector(vPosition, oMatrix, vPosition);
    m_pUnk1C->Unk7F084118(vPosition);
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

void AWeaponBubbleWand::Unk7F18D47C(const TMatrix44 &a_rcTransform)
{
    m_pUnk04->Unk7F05BBDC(a_rcTransform);
    if (m_pUnk18) {
        m_pUnk18->Unk7F22CB78();
        TMatrix44 oMatrix;
        m_pUnk04->Unk7F05C25C(m_iUnk10, oMatrix);
        m_pUnk18->m_vUnk20 = oMatrix.GetTranslation();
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
