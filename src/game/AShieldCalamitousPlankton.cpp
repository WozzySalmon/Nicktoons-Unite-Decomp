// Unit 0x7F1F3E1C-0x7F1F429C: AShieldCalamitousPlankton
// (include/game/AShieldCalamitousPlankton.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc" (as in AShieldCalamitousCrocker).
#include "toshi/TRenderName.h"
#include "game/AShieldCalamitousPlankton.h"
#include "game/ACalamitous.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F1F4734.h"
#include "game/TUnk7F1ED53C.h"

TDEFINE_CLASS_NORUNTIME(AShieldCalamitousPlankton, AShield, 0x10000, 1);

extern TPString8 lbl_80197020 __asm__("lbl_80197020");
extern const TFLOAT lbl_80198384 __asm__("lbl_80198384");

AShieldCalamitousPlankton::AShieldCalamitousPlankton(void *a_pUnk, const TVector4 &a_rcUnk)
    : AShield(lbl_80197020, TString8("fx_planktonshieldglow", TNULL), a_pUnk, 1.0f)
{
    Unk7F0827A0();
    for (TINT i = 0; i < 3; i++)
        m_apUnk150[i] = new TUnk7F1F4734();
    m_vUnk180 = a_rcUnk;
    m_iUnk170 = -1;
}

AShieldCalamitousPlankton::~AShieldCalamitousPlankton()
{
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        TUnk7F1ED53C *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldCalamitousPlankton::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    m_pUnk20->m_iUnk38 = 0x80;
}

void AShieldCalamitousPlankton::Unk7F1ECBF8()
{
    AShield::Unk7F1ECBF8();
}

void AShieldCalamitousPlankton::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15C == 1)
        AShield::Unk7F082B5C(a_fDeltaTime);
}

void AShieldCalamitousPlankton::Unk7F084118(const TVector4 &a_rcPosition)
{
    // The shield sits at the position plus its offset at 0x180.
    TVector4 vPosition = a_rcPosition;
    vPosition.Add(m_vUnk180);
    AShield::Unk7F084118(vPosition);
}

void AShieldCalamitousPlankton::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iUnk15C == 0)
        return;
    const TClass *pClass = &ACalamitous::ms_oClass;
    if (((TObject *)a_pUnk)->GetClass()->IsA(pClass))
        return;
    if (Unk7F1ED224(a_pUnk))
        return;
    TUnk7F1ED53C *p = Unk7F1ED1F8();
    if (!p)
        return;
    TVector4 v = m_vTranslation;
    v.y = m_fUnk174 * lbl_80198384 + v.y;
    p->Unk7F1ED9E0(v, a_pOut, a_pUnk);
}

TFLOAT AShieldCalamitousPlankton::UnkStrippedNegOne() { return -1.0f; }
TFLOAT AShieldCalamitousPlankton::UnkStrippedZero() { return 0.0f; }
