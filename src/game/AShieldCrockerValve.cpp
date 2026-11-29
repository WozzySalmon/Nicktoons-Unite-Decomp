// Unit 0x7F1F3288-0x7F1F34B4: AShieldCrockerValve
// (include/game/AShieldCrockerValve.h). The shield-impact effect it creates
// is in game/Unk7F1F31EC.cpp, the source file before this one.

#include <new>
#include "game/AShieldCrockerValve.h"

TDEFINE_CLASS_NORUNTIME(AShieldCrockerValve, AShield, 0x10000, 1);

AShieldCrockerValve::~AShieldCrockerValve()
{
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        TUnk7F1ED53C *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldCrockerValve::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
}

void AShieldCrockerValve::Unk7F1ECBF8()
{
    AShield::Unk7F1ECBF8();
}

void AShieldCrockerValve::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15C == 1)
        AShield::Unk7F082B5C(a_fDeltaTime);
}

void AShieldCrockerValve::Unk7F084118(const TVector4 &a_rcPosition)
{
    AShield::Unk7F084118(a_rcPosition);
}

TFLOAT AShieldCrockerValve::UnkStrippedZero()
{
    return 0.0f;
}

const TCHAR *AShieldCrockerValve::UnkStrippedName()
{
    return "fx_ttshieldglow";
}

TFLOAT AShieldCrockerValve::UnkStrippedOne()
{
    return 1.0f;
}
