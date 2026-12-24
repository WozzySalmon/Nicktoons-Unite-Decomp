// Unit 0x7F1F31EC-0x7F1F3288: TUnk7F1F31EC, the shield-impact effect
// (include/game/TUnk7F1F31EC.h) that AShieldCrockerValve creates. A source
// file of its own: its string, constant and vtable come before the next
// file's "bad_alloc" in .rodata, and it reads no <new>.
#include "game/TUnk7F1F31EC.h"

TUnk7F1F31EC::TUnk7F1F31EC()
    : AShieldEffect(TString8("fx_dpshieldimpact"), 1.25f)
{
}

TUnk7F1F31EC::~TUnk7F1F31EC()
{
}
