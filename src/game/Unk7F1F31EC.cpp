// Unit 0x7F1F31EC-0x7F1F3288: ADoomsdayShieldEffect, the shield-impact effect
// (include/game/ADoomsdayShieldEffect.h) that AShieldCrockerValve creates. A source
// file of its own: its string, constant and vtable come before the next
// file's "bad_alloc" in .rodata, and it reads no <new>.
#include "game/ADoomsdayShieldEffect.h"

ADoomsdayShieldEffect::ADoomsdayShieldEffect()
    : AShieldEffect(TString8("fx_dpshieldimpact"), 1.25f)
{
}

ADoomsdayShieldEffect::~ADoomsdayShieldEffect()
{
}
