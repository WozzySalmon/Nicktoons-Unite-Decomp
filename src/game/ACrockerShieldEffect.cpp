// Unit 0x7F1F4734-0x7F1F4810: ACrockerShieldEffect, the "fx_ttshieldimpact" effect
// (include/game/ACrockerShieldEffect.h) that AShieldCalamitousCrocker and
// AShieldCalamitousPlankton create. The next unit is APopperShieldEffect.
#include <new>
#include "game/ACrockerShieldEffect.h"

// The linker removed a function that returned 0.0f; its constant stays in
// .rodata between "bad_alloc" and the effect's name.
static TSTRIPPED TFLOAT ACrockerShieldEffect_StrippedZero()
{
    return 0.0f;
}

ACrockerShieldEffect::ACrockerShieldEffect()
    : AShieldEffect(TString8("fx_ttshieldimpact", TNULL), 1.0f)
{
}

ACrockerShieldEffect::~ACrockerShieldEffect()
{
}

void ACrockerShieldEffect::Start(const TVector4 &a_rcPosition, TVector4 *a_pHitPosition, void *a_pAttacker)
{
    AShieldEffect::Start(a_rcPosition, a_pHitPosition, a_pAttacker);
}

void ACrockerShieldEffect::Update(TFLOAT a_fDeltaTime)
{
    AShieldEffect::Update(a_fDeltaTime);
}
