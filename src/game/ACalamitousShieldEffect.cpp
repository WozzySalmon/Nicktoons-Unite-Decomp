// Unit 0x7F1F34B4-0x7F1F3524: ACalamitousShieldEffect, the "fx_ttshieldimpact" effect
// (include/game/ACalamitousShieldEffect.h) that AShieldCalamitous creates. A source
// file of its own: its "bad_alloc", string, constant and vtable come before
// the next file's "bad_alloc" in .rodata (as game/ADoomsdayShieldEffect.cpp before
// AShieldCrockerValve).
#include <new>
#include "game/ACalamitousShieldEffect.h"

// Stripped by the original linker; defined here, before the destructor, its
// string and 1.0f come before the vtable.
ACalamitousShieldEffect::ACalamitousShieldEffect()
    : AShieldEffect(TString8("fx_ttshieldimpact"), 1.0f)
{
}

ACalamitousShieldEffect::~ACalamitousShieldEffect()
{
}

void ACalamitousShieldEffect::Start(const TVector4 &a_rPosition, TVector4 *a_pHitPosition, void *a_pAttacker)
{
    AShieldEffect::Start(a_rPosition, a_pHitPosition, a_pAttacker);
}

void ACalamitousShieldEffect::Update(TFLOAT a_fDeltaTime)
{
    AShieldEffect::Update(a_fDeltaTime);
}
