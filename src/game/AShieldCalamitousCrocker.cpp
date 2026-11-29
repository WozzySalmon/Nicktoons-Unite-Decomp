// Unit 0x7F1F399C-0x7F1F3E1C (was game/Unk7F1F399C.cpp):
// AShieldCalamitousCrocker (include/game/AShieldCalamitousCrocker.h).
#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "game/AShieldCalamitousCrocker.h"
#include "game/TUnk7F1F4734.h"
#include "game/ACalamitous.h"
#include "game/ACameraCollisionEdge.h"

// The shield's pooled name.
extern TPString8 lbl_80197000 __asm__("lbl_80197000");
extern const TFLOAT lbl_80198384;

TDEFINE_CLASS_NORUNTIME(AShieldCalamitousCrocker, AShield, 0x10000, 1);

AShieldCalamitousCrocker::AShieldCalamitousCrocker(void *a_pUnk, const TVector4 &a_rUnk)
    : AShield(lbl_80197000, TString8("fx_crockershieldglow"), a_pUnk, 1.0f)
{
    Unk7F0827A0();
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        *pp = new TUnk7F1F4734();
        pp++;
    } while (--i);
    m_vUnk180 = a_rUnk;
    m_iUnk170 = -1;
}

AShieldCalamitousCrocker::~AShieldCalamitousCrocker()
{
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        TUnk7F1ED53C *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldCalamitousCrocker::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    m_pUnk20->m_iUnk38 = 0x80;
}

void AShieldCalamitousCrocker::Unk7F1ECBF8()
{
    AShield::Unk7F1ECBF8();
}

void AShieldCalamitousCrocker::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15C == 1)
        AShield::Unk7F082B5C(a_fDeltaTime);
}

void AShieldCalamitousCrocker::Unk7F084118(const TVector4 &a_rcPosition)
{
    // The shield sits at the position plus its offset at 0x180.
    TVector4 vPosition = a_rcPosition;
    vPosition.Add(m_vUnk180);
    AShield::Unk7F084118(vPosition);
}

void AShieldCalamitousCrocker::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    TObject *pObject = (TObject *)a_pUnk;
    if (m_iUnk15C != 0) {
        TClass *pClass = &ACalamitous::ms_oClass;
        if (!pObject->GetClass()->IsA(pClass) && !Unk7F1ED224(pObject)) {
            TUnk7F1ED53C *p = Unk7F1ED1F8();
            if (p) {
                TVector4 v = m_vTranslation;
                v.y += m_fUnk174 * lbl_80198384;
                p->Unk7F1ED9E0(v, a_pOut, a_pUnk);
            }
        }
    }
}

TFLOAT AShieldCalamitousCrocker::UnkStrippedNegOne() { return -1.0f; }
TFLOAT AShieldCalamitousCrocker::UnkStrippedZero() { return 0.0f; }
