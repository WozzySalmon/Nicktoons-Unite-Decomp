// Unit 0x7F1F3288-0x7F1F34B4: AShieldCrockerValve
// (include/game/AShieldCrockerValve.h). The shield-impact effect it creates
// is in game/ADoomsdayShieldEffect.cpp, the source file before this one.

#include <new>
#include "game/AShieldCrockerValve.h"

TDEFINE_CLASS_NORUNTIME(AShieldCrockerValve, AShield, 0x10000, 1);

AShieldCrockerValve::~AShieldCrockerValve()
{
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        AShieldEffect *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldCrockerValve::Raise()
{
    AShield::Raise();
}

void AShieldCrockerValve::Lower()
{
    AShield::Lower();
}

void AShieldCrockerValve::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iShieldUp == 1)
        AShield::Tick(a_fDeltaTime);
}

void AShieldCrockerValve::SetPosition(const TVector4 &a_rcPosition)
{
    AShield::SetPosition(a_rcPosition);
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
