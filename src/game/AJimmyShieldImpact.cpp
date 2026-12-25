// Unit 0x7F1EDF54-0x7F1EDFF8: AJimmyShieldImpact, the shield-impact effect
// (include/game/AJimmyShieldImpact.h) that AShieldJimmy creates. Like the other
// small effects it reads no <new>: its string, constant and vtable start its
// .rodata range.
#include "game/AJimmyShieldImpact.h"

AJimmyShieldImpact::AJimmyShieldImpact()
    : AShieldEffect(TString8("fx_jnshieldimpact", TNULL), 1.0f)
{
    m_iHitSound = 0x41;
}

AJimmyShieldImpact::~AJimmyShieldImpact()
{
}
