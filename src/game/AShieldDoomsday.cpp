// Unit 0x7F1F2CDC-0x7F1F31EC: AShieldDoomsday (include/game/AShieldDoomsday.h).
// The Vlad shield: an AShield with three shield-impact effects at 0x150.

#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AShieldDoomsday.h"
#include "game/APlayerEntity.h"

TDEFINE_CLASS_NORUNTIME(AShieldDoomsday, AShield, 0x10000, 1);

AShieldDoomsday::AShieldDoomsday(void *a_pUnk)
    : AShield(lbl_80197030, TString8("fx_vladshieldglow", TNULL), a_pUnk, 1.25f)
{
    TUnk7F1ED53C **pp = m_apUnk150;
    for (TINT i = 3; i != 0; i--) {
        *pp = new TUnk7F1F31EC;
        pp++;
    }
    m_iUnk170 = 0xA0;
}

AShieldDoomsday::~AShieldDoomsday()
{
    AShieldDoomsday::Unk7F1ECBF8();

    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        TUnk7F1ED53C *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldDoomsday::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    m_iUnk15C = 1;
    Unk7F08461C(1);
    m_pUnk20->m_iUnk38 = 0;

    {
        TRef<AModelInstance> refModel(m_pAnimD0->GetModelRef());
        refModel->Unk7F05C5A0(lbl_80198398);
    }

    TVector4 vec;
    ((APlayerEntity *)m_pUnk160)->Unk7F0840F0(vec);
    Unk7F084118(vec);
    m_pModel168->Unk7F05C010(1);
    Unk7F0823C4(1);
}

void AShieldDoomsday::Unk7F1ECBF8()
{
    if (m_iUnk15C)
        AShield::Unk7F1ECBF8();
}

void AShieldDoomsday::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pUnk2)
{
    if (!m_iUnk15C)
        return;
    switch (a_iUnk) {
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 0x6F:
        Unk7F1ECBF8();
        return;
    default:
        break;
    }
    if (Unk7F1ED224(a_pUnk))
        return;
    TUnk7F1ED53C *pEffect = Unk7F1ED1F8();
    if (!pEffect)
        return;
    TVector4 vec = m_vTranslation;
    vec.y += lbl_80198384 * 1.25f;
    pEffect->Unk7F1ED9E0(vec, a_pUnk2, a_pUnk);
}

TFLOAT AShieldDoomsday::UnkStrippedMinusOne()
{
    return -1.0f;
}

void AShieldDoomsday::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15C)
        AShield::Unk7F082B5C(a_fDeltaTime);
}

void AShieldDoomsday::Unk7F084118(const TVector4 &a_rcPosition)
{
    AShield::Unk7F084118(a_rcPosition);
}

