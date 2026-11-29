// Unit 0x7F1F0074-0x7F1F0768: AShieldDanny (include/game/AShieldDanny.h).
// The small shield effects it creates live in the AShieldBob unit just after
// this one (fn_7F1F0768 and fn_7F1F0CBC).

#include <new>
#include "game/AShieldDanny.h"
#include "game/TUnk7F1F0CBC.h"
// The original unit has the two inline TRenderName strings from this header.
#include "toshi/TTextureFactory.h"
#include "toshi/TMatrix44.h"

extern const TFLOAT lbl_80198384;
extern const TFLOAT lbl_801984C8;
// The shield's pooled name, passed to AShield's constructor.
extern TPString8 lbl_80197008 __asm__("lbl_80197008");

TDEFINE_CLASS_NORUNTIME(AShieldDanny, AShield, 0x10000, 1);

AShieldDanny::AShieldDanny(void *a_pUnk)
    : AShield(lbl_80197008, TString8("fx_dpshieldglow", TNULL), a_pUnk, 1.0f)
{
    TUnk7F1F0768 *pGhost = m_aGhost;
    TINT i = 2;
    do {
        pGhost->Unk7F1F0768Ctor();
        pGhost++;
    } while (i-- != 0);

    TUnk7F1F0768 *p0 = &m_aGhost[0];
    TUnk7F1F0768 *p1 = &m_aGhost[1];
    TUnk7F1F0768 *p2 = &m_aGhost[2];
    TUnk7F1ED53C **pp = m_apUnk150;
    TUnk7F1ED53C **ppEnd = pp + 2;
    do {
        *pp = new TUnk7F1F0CBC(1.0f);
        pp++;
    } while ((TINT)pp <= (TINT)ppEnd);


    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    p0->Unk7F1F0AB0(oMatrix, 0.0f, 1.0f);
    oMatrix = TMatrix44::IDENTITY;
    oMatrix.Unk7F293358(lbl_801984C8 * (1.0f / 3.0f));
    oMatrix.Unk7F293218(2.0f * lbl_801984C8 * (1.0f / 3.0f));
    p1->Unk7F1F0AB0(oMatrix, 1.0f / 3.0f, 1.0f);
    oMatrix = TMatrix44::IDENTITY;
    oMatrix.Unk7F293358(2.0f * lbl_801984C8 * (1.0f / 3.0f));
    oMatrix.Unk7F293218(lbl_801984C8 * (-2.0f / 3.0f));
    p2->Unk7F1F0AB0(oMatrix, 2.0f / 3.0f, 1.0f);
    m_iUnk170 = 0x43;
}

AShieldDanny::~AShieldDanny()
{
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        TUnk7F1ED53C *p = *pp++;
        if (p)
            delete p;
    } while (--i);

    TUnk7F1F0768 *pBegin = m_aGhost;
    if (pBegin != TNULL) {
        TUnk7F1F0768 *pGhost = pBegin + 3;
        while (pBegin != pGhost)
            (--pGhost)->Unk7F1F0868(0);
    }
}

void AShieldDanny::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15C != 0) {
        AShield::Unk7F082B5C(a_fDeltaTime);
        for (TINT i = 0; i < 3; i++)
            m_aGhost[i].Unk7F1F0BC4(a_fDeltaTime);
    }
}

void AShieldDanny::Unk7F084118(const TVector4 &a_rcPosition)
{
    AShield::Unk7F084118(a_rcPosition);
    TVector4 oVec = a_rcPosition;
    oVec.y += lbl_80198384;
    for (TINT i = 0; i < 3; i++)
        m_aGhost[i].Unk7F1F0C98(oVec);
}

void AShieldDanny::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    TVector4 oVec = m_vTranslation;
    oVec.y += lbl_80198384;
    for (TINT i = 0; i < 3; i++)
        m_aGhost[i].Unk7F1F0B4C(oVec);
}

void AShieldDanny::Unk7F1ECBF8()
{
    if (m_iUnk15C != 0) {
        AShield::Unk7F1ECBF8();
        for (TINT i = 0; i < 3; i++)
            m_aGhost[i].Unk7F1F0B9C();
    }
}

void AShieldDanny::Unk7F1ECD24(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
    AShield::Unk7F1ECD24(a_rPosition, a_rDirection);
    // Not written yet: the original then starts the effect named
    // lbl_80197200 at a_rPosition facing a_rDirection (fn_7F21D4E8) and
    // calls fn_7F233DBC on its emitter.
}
