// Unit 0x7F1F1F3C-0x7F1F2734: AShieldVlad (include/game/AShieldVlad.h).
// The other three shield-glow handles and the impact effect AShieldVlad
// allocates are in game/Unk7F1F0768.cpp; AShieldBob's impact effect is the
// unit before this one (game/TUnk7F1F1AF4.cpp).

#include <new>
// AShieldVlad.h's stripped inline writes the empty string just after
// "bad_alloc", as in the original's .rodata.
#include "game/AShieldVlad.h"
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AParticle.h"
#include "game/TUnk7F1ED53C.h"
#include "game/TUnk7F1F0CBC.h"
#include "game/TUnk7F1F1AF4.h"

TDEFINE_CLASS_NORUNTIME(AShieldVlad, AShield, 0x10000, 1);

AShieldVlad::AShieldVlad(TINT a_iUnk, TFLOAT a_fUnk)
    : AShield(lbl_80197030, TString8("fx_vladshieldglow", TNULL), (void *)a_iUnk, a_fUnk)
{
    TUnk7F1F0768 *pGhost0 = m_aUnk180;
    TUnk7F1F0768 *pGhost1 = m_aUnk180 + 1;
    TUnk7F1F0768 *pGhost2 = m_aUnk180 + 2;
    TUnk7F1ED53C **pp = m_apUnk150;
    TUnk7F1ED53C **ppEnd = m_apUnk150 + 2;
    do {
        *pp = new TUnk7F1F0CBC(a_fUnk);
        pp++;
    } while ((TINT)pp <= (TINT)ppEnd);

    TMatrix44 m;
    m = TMatrix44::IDENTITY;
    pGhost0->Unk7F1F0978(TString8("fx_vladshieldghost", TNULL));
    pGhost0->Unk7F1F0AB0(m, 0.0f, a_fUnk);

    m = TMatrix44::IDENTITY;
    m.Unk7F293358(lbl_801984C8 * 0.33333334f);
    m.Unk7F293218(2.0f * lbl_801984C8 * 0.33333334f);
    pGhost1->Unk7F1F0978(TString8("fx_vladshieldghost", TNULL));
    pGhost1->Unk7F1F0AB0(m, 0.33333334f, a_fUnk);

    m = TMatrix44::IDENTITY;
    m.Unk7F293358(2.0f * lbl_801984C8 * 0.33333334f);
    m.Unk7F293218(lbl_801984C8 * -0.66666669f);
    pGhost2->Unk7F1F0978(TString8("fx_vladshieldghost", TNULL));
    pGhost2->Unk7F1F0AB0(m, 0.66666669f, a_fUnk);
    m_iUnk170 = 0x43;
}

AShieldVlad::~AShieldVlad()
{
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        TUnk7F1ED53C *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldVlad::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    m_pUnk20->m_iUnk38 = 0x80;
    TVector4 v = m_vTranslation;
    v.y += m_fUnk174 * lbl_80198384;
    for (TINT i = 3; i; i--)
        m_aUnk180[3 - i].Unk7F1F0B4C(v);
}

void AShieldVlad::Unk7F1ECBF8()
{
    if (m_iUnk15C != 0) {
        AShield::Unk7F1ECBF8();
        for (TINT i = 3; i; i--)
            m_aUnk180[3 - i].Unk7F1F0B9C();
    }
}

void AShieldVlad::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iUnk15C != 0 && !Unk7F1ED224(a_pUnk)) {
        TUnk7F1ED53C *pEffect = Unk7F1ED1F8();
        if (pEffect != TNULL) {
            TVector4 v = m_vTranslation;
            v.y += m_fUnk174 * lbl_80198384;
            pEffect->m_iUnkC = ((TUINT32)(a_iUnk - 0x1D) <= 2) ? 0xAB : 0x44;
            pEffect->Unk7F1ED9E0(v, a_pOut, a_pUnk);
        }
    }
}

void AShieldVlad::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15C != 0) {
        AShield::Unk7F082B5C(a_fDeltaTime);
        for (TINT i = 3; i; i--)
            m_aUnk180[3 - i].Unk7F1F0BC4(a_fDeltaTime);
    }
}

void AShieldVlad::Unk7F084118(const TVector4 &a_rcPosition)
{
    AShield::Unk7F084118(a_rcPosition);
    TVector4 v = a_rcPosition;
    v.y += m_fUnk174 * lbl_80198384;
    for (TINT i = 3; i; i--)
        m_aUnk180[3 - i].Unk7F1F0C98(v);
}

void AShieldVlad::Unk7F1ECD24(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
}

TFLOAT AShieldVlad::UnkStripped2()
{
    return -1.0f;
}
