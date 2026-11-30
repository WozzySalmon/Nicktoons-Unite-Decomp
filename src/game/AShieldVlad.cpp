// Unit 0x7F1F1AF4-0x7F1F2734: AShieldBob's impact effect followed by
// AShieldVlad (include/game/AShieldVlad.h). The other three shield-glow
// handles and the impact effect AShieldVlad allocates are in the preceding
// unit, game/Unk7F1F0768.cpp.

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

TUnk7F1F1AF4::TUnk7F1F1AF4()
    : TUnk7F1ED53C(TString8("fx_sbshieldimpact", TNULL), 1.0f)
{
    m_pUnk40 = TNULL;
    m_iUnk48 = 0;
    // The 15 records the particle effect's particles point into.
    m_pUnk44 = new TUnk7F1F1AF4Record[15];
}

TUnk7F1F1AF4::~TUnk7F1F1AF4()
{
    if (m_pUnk40 != TNULL) {
        TNodeList<AParticle> *pList = &m_pUnk40->m_oParticleList;
        TNodeList<AParticle>::Iterator it = TNULL;
        TNodeList<AParticle>::Iterator itEnd = pList->End();
        it = pList->Begin();
        do {
            it->m_iUnk6C = 0;
            it++;
        } while (it != itEnd);
    }
    if (m_pUnk44) {
        delete[] m_pUnk44;
        m_pUnk44 = TNULL;
    }
}

void TUnk7F1F1AF4::Unk7F1ED9E0(const TVector4 &a_rPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    TUnk7F1ED53C::Unk7F1ED9E0(a_rPosition, a_pUnk, a_pUnk2);
    m_iUnk48 = 1;

    TVector4 vDir = *a_pUnk - a_rPosition;
    TVector4 *pDir = &vDir;
    pDir->Normalise();
    pDir->w = lbl_8009E2DC;
    TVector4 vScaled;
    vScaled.Multiply(*pDir, lbl_80198388);
    TVector4 vPos = a_rPosition + vScaled;
    if (TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_8019724C, vPos, vDir, 1) != TNULL) {
        m_pUnk40 = TUnk7F21D4E8::ms_pSingleton->Unk7F22CE88Ex(lbl_8019724C);
        m_pUnk40->Unk7F233DBC(0xF);
        TNodeList<AParticle> *pList = &m_pUnk40->m_oParticleList;
        TNodeList<AParticle>::Iterator it = pList->Begin();
        TNodeList<AParticle>::Iterator itEnd = pList->End();
        TINT j = 0;
        while (it != itEnd) {
            it->m_iUnk6C = (TINT)&m_pUnk44[j];
            it++;
            j++;
        }
        m_pUnk40->Unk7F233FCC();
    }
}

void TUnk7F1F1AF4::Unk7F1EDCD8(TFLOAT a_fDeltaTime)
{
    TUnk7F1ED53C::Unk7F1EDCD8(a_fDeltaTime);
    TUnk7F22CE88Obj *pEffectList = m_pUnk40;
    if (pEffectList != TNULL) {
        TUnk7F22CF48Obj *pEffect = pEffectList->m_pUnkC->m_pUnk0;
        if (m_iUnk48 == 0 && pEffect->m_pUnk110->Unk7F233E20() == 0) {
            TNodeList<AParticle> *pList = &pEffectList->m_oParticleList;
            TNodeList<AParticle>::Iterator it = pList->Begin();
            TNodeList<AParticle>::Iterator itEnd = pList->End();
            while (it != itEnd) {
                it->m_iUnk6C = 0;
                it++;
            }
            pEffect->Unk7F22CF78();
            m_pUnk40 = TNULL;
        } else {
            TNodeList<AParticle> *pList = &pEffectList->m_oParticleList;
            TNodeList<AParticle>::Iterator it = pList->Begin();
            TNodeList<AParticle>::Iterator itEnd = pList->End();
            TINT j = 0;
            while (it != itEnd) {
                it->m_iUnk6C = (TINT)&m_pUnk44[j];
                it++;
                j++;
            }
            m_pUnk40->Unk7F233FCC();
        }
    }
    m_iUnk48 = 0;
}

TDEFINE_CLASS_NORUNTIME(AShieldVlad, AShield, 0x10000, 1);

AShieldVlad::AShieldVlad(TINT a_iUnk, TFLOAT a_fUnk)
    : AShield(lbl_80197030, TString8("fx_vladshieldglow", TNULL), (void *)a_iUnk, a_fUnk)
{
    TUnk7F1F0768 *pGhost = m_aUnk180;
    TINT iGhost = 2;
    do {
        pGhost->Unk7F1F0768Ctor();
        pGhost++;
    } while (iGhost-- != 0);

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
    pGhost0->Unk7F1F0AB0(m, lbl_80198388, a_fUnk);

    m = TMatrix44::IDENTITY;
    m.Unk7F293358(lbl_801984C8 * 0.33333334f);
    m.Unk7F293218(2.0f * lbl_801984C8 * 0.33333334f);
    pGhost1->Unk7F1F0978(TString8("fx_vladshieldghost", TNULL));
    pGhost1->Unk7F1F0AB0(m, 0.33333334f, a_fUnk);

    m = TMatrix44::IDENTITY;
    m.Unk7F293358(2.0f * lbl_801984C8 * 0.33333334f);
    m.Unk7F293218(lbl_801984C8 * -0.66666669f);
    pGhost2->Unk7F1F0978(TString8("fx_vladshieldghost", TNULL));
    pGhost2->Unk7F1F0AB0(m, -1.0f, a_fUnk);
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

    TUnk7F1F0768 *p = &m_aUnk180[3];
    TUnk7F1F0768 *pStart = m_aUnk180;
    if (pStart != TNULL && pStart != p) {
        do {
            --p;
            p->Unk7F1F0868(0);
        } while (p != pStart);
    }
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
