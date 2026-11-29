// Unit 0x7F1F3524-0x7F1F399C (was part of game/Unk7F1F34B4.cpp):
// AShieldCalamitous, a shield for the Calamitous boss
// (include/game/AShieldCalamitous.h). Its impact effect is the source file
// before it, game/Unk7F1F34B4.cpp.
#include <new>
// Nothing here uses it, but the original's .rodata has its "" and
// "[ERROR] %s is to long..." after "bad_alloc" (as in the other shields).
#include "toshi/TRenderName.h"
#include "game/ACalamitous.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AShield.h"
#include "game/AShieldCalamitous.h"
#include "game/TUnk7F1ED53C.h"

extern const TFLOAT lbl_80198384 __asm__("lbl_80198384");

TDEFINE_CLASS_NORUNTIME(AShieldCalamitous, AShield, 0x10000, 1);

AShieldCalamitous::AShieldCalamitous(void *a_pUnk, const TVector4 &a_rVec)
    : AShieldJimmy(a_pUnk, 1.0f)
{
    Unk7F0827A0();
    m_iUnk170 = -1;
    m_vUnk1B0 = a_rVec;
}

AShieldCalamitous::~AShieldCalamitous()
{
}

void AShieldCalamitous::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    m_pUnk20->m_iUnk38 = 0x80;
    TVector4 v = m_vTranslation;
    v.Add(m_vUnk1B0);
    TUnk7F1EE708 *pUnk = m_aUnk180;
    TINT i = 3;
    do {
        pUnk->Unk7F1EE708(v);
        pUnk++;
    } while (--i);
}

void AShieldCalamitous::Unk7F1ECBF8()
{
    AShieldJimmy::Unk7F1ECBF8();
}

void AShieldCalamitous::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AShieldJimmy::Unk7F082B5C(a_fDeltaTime);
}

void AShieldCalamitous::Unk7F084118(const TVector4 &a_rcPosition)
{
    TVector4 v = a_rcPosition;
    v.Add(m_vUnk1B0);
    AShield::Unk7F084118(v);
    v.y += m_fUnk174 * lbl_80198384;
    TUnk7F1EE708 *pUnk = m_aUnk180;
    TINT i = 3;
    do {
        pUnk->Unk7F1EE938(v);
        pUnk++;
    } while (--i);
}

void AShieldCalamitous::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iUnk15C == 0)
        return;
    const TClass *pBossClass = &ACalamitous::ms_oClass;
    TObject *pObject = (TObject *)a_pUnk;
    if (pObject->GetClass()->IsA(pBossClass))
        return;
    if (Unk7F1ED224((TObject *)a_pUnk))
        return;
    TUnk7F1ED53C *pEffect = Unk7F1ED1F8();
    if (!pEffect)
        return;
    TVector4 v = m_vTranslation;
    v.y += m_fUnk174 * lbl_80198384;
    pEffect->Unk7F1ED9E0(v, a_pOut, a_pUnk);
}

TFLOAT AShieldCalamitous::UnkStrippedNegOne() { return -1.0f; }
TFLOAT AShieldCalamitous::UnkStrippedZero() { return 0.0f; }
