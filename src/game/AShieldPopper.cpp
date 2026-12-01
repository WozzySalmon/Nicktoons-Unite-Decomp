#include <new>
#include "game/AShieldPopper.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"

TDEFINE_CLASS_NORUNTIME(AShieldPopper, AShield, 0x10000, 1);

// The pooled name of all the popper shields (an sdata TPString8) and the
// sdata2 constants the original loads by address.
extern TPString8 lbl_80197030 __asm__("lbl_80197030");
extern TFLOAT lbl_80198384 __asm__("lbl_80198384");
extern TFLOAT lbl_80198398 __asm__("lbl_80198398");

AShieldPopper::AShieldPopper(void *a_pOwner)
    : AShield(lbl_80197030, "fx_vladshieldglow", a_pOwner, 1.4f)
{
    for (TINT i = 0; i < 3; i++)
        m_apUnk150[i] = new TUnk7F1F4810();
    m_iUnk170 = 0xA0;
}

AShieldPopper::~AShieldPopper()
{
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        TUnk7F1ED53C *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldPopper::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    m_iUnk15C = 1;
    ((APlayerEntity *)m_pUnk160)->Unk7F084614();
    m_pUnk20->m_iUnk38 = 0x80;

    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        oRef->Unk7F05C5A0(lbl_80198398);
    }

    TVector4 oVec;
    ((APlayerEntity *)m_pUnk160)->Unk7F0840F0(oVec);
    Unk7F084118(oVec);
    m_pModel168->Unk7F05C010(1);
    Unk7F0823C4(1);
}

void AShieldPopper::Unk7F1ECBF8()
{
    if (m_iUnk15C != 0)
        AShield::Unk7F1ECBF8();
}

void AShieldPopper::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iUnk15C == 0)
        return;

    TUnk7F0A7658 *pOwner = (TUnk7F0A7658 *)((char *)m_pUnk160 - 0x10);
    // Slot 157 (0x4E8). r4 still holds a_pUnk at the call, so it is passed
    // through; the original also tests the result, which this doesn't model.
    pOwner->Unk7F0A3D8C((TINT)a_pUnk);
    if (Unk7F1ED224(a_pUnk) != 0)
        return;
    TUnk7F1ED53C *pEffect = Unk7F1ED1F8();
    if (pEffect) {
        TVector4 oVec;
        ((APlayerEntity *)m_pUnk160)->Unk7F0840F0(oVec);
        oVec.w += lbl_80198384 * 0.35f;
        pEffect->Unk7F1ED9E0(oVec, a_pOut, a_pUnk);
    }
}

void AShieldPopper::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15C != 0)
        AShield::Unk7F082B5C(a_fDeltaTime);
}

void AShieldPopper::Unk7F084118(const TVector4 &a_rcPosition)
{
    AShield::Unk7F084118(a_rcPosition);
}

TFLOAT AShieldPopper::UnkStrippedNegativeOne()
{
    return -1.0f;
}
