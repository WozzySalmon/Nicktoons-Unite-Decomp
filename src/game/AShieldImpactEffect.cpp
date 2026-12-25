// Unit 0x7F1F0CBC-0x7F1F0D68: AShieldImpactEffect, the "fx_dpshieldimpact" effect
// the shields create (include/game/AShieldImpactEffect.h).
#include <new>
#include "game/AShieldDanny.h" // its stripped inline adds the "" after "bad_alloc"
#include "game/AShieldImpactEffect.h"

AShieldImpactEffect::AShieldImpactEffect(TFLOAT a_fRadius)
    : AShieldEffect(TString8("fx_dpshieldimpact"), a_fRadius)
{
    m_iHitSound = 0x44;
}

AShieldImpactEffect::~AShieldImpactEffect()
{
}
