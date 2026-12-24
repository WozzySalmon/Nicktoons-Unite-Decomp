// Unit 0x7F1EDF54-0x7F1EDFF8: TUnk7F1EDF54, the shield-impact effect
// (include/game/TUnk7F1EDF54.h) that AShieldJimmy creates. Like the other
// small effects it reads no <new>: its string, constant and vtable start its
// .rodata range.
#include "game/TUnk7F1EDF54.h"

TUnk7F1EDF54::TUnk7F1EDF54()
    : AShieldEffect(TString8("fx_jnshieldimpact", TNULL), 1.0f)
{
    m_iUnkC = 0x41;
}

TUnk7F1EDF54::~TUnk7F1EDF54()
{
}
