// Unit 0x7F1F429C-0x7F1F4734: AShieldCalamitousVlad
// (include/game/AShieldCalamitousVlad.h). Its parent AShieldVlad is in
// game/Unk7F1F1AF4.cpp; the Calamitous boss is in game/Unk7F11399C.cpp.

#include <new>
// The original has TRenderName.h's "" and "[ERROR] ..." after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AShieldCalamitousVlad.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F1F0B4C.h"

// The shared -0.65f in .sdata2, reached through r13.
extern TFLOAT lbl_80198384;

// Written first so GetClass is the file's first global symbol and the
// _GLOBAL_.I/.D names match the original's.
TDEFINE_CLASS_NORUNTIME(AShieldCalamitousVlad, AShield, 0x10000, 1);

AShieldCalamitousVlad::AShieldCalamitousVlad(TINT a_iUnk, const TVector4 &a_rcVec)
    : AShieldVlad(a_iUnk, 1.0f)
{
    Unk7F0827A0();
    m_iUnk170 = -1;
    m_vecUnk1A0 = a_rcVec;
}

TFLOAT AShieldCalamitousVlad::UnkStrippedMinusOne()
{
    return -1.0f;
}

TFLOAT AShieldCalamitousVlad::UnkStrippedZero()
{
    return 0.0f;
}

AShieldCalamitousVlad::~AShieldCalamitousVlad()
{
}

void AShieldCalamitousVlad::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    m_pUnk20->m_iUnk38 = 0x80;
    TVector4 v = m_vTranslation;
    v.Add(m_vecUnk1A0);
    for (TINT i = 0; i < 3; i++)
        m_aUnk180[i].Unk7F1F0B4C(v);
}

void AShieldCalamitousVlad::Unk7F1ECBF8()
{
    AShieldVlad::Unk7F1ECBF8();
}

void AShieldCalamitousVlad::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AShieldVlad::Unk7F082B5C(a_fDeltaTime);
}

void AShieldCalamitousVlad::Unk7F084118(const TVector4 &a_rcVec)
{
    TVector4 v = a_rcVec;
    v.Add(m_vecUnk1A0);
    AShield::Unk7F084118(v);
    v.y += m_fUnk174 * lbl_80198384;
    for (TINT i = 0; i < 3; i++)
        m_aUnk180[i].Unk7F1F0C98(v);
}

void AShieldCalamitousVlad::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iUnk15C != 0) {
        TObject *pObject = (TObject *)a_pUnk;
        const TClass *pClass = &ACalamitous::ms_oClass;
        if (!pObject->GetClass()->IsA(pClass) && !Unk7F1ED224(pObject)) {
            TUnk7F1ED53C *pEffect = Unk7F1ED1F8();
            if (pEffect) {
                TVector4 v = m_vTranslation;
                v.Add(m_vecUnk1A0);
                pEffect->Unk7F1ED9E0(v, a_pOut, a_pUnk);
            }
        }
    }
}
