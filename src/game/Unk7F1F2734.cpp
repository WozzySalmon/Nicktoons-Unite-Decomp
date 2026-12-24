// Unit 0x7F1F2734-0x7F1F27D8: TUnk7F1F2734, the invulnerability-shield
// impact effect (include/game/TUnk7F1F2734.h) that AShieldInvulnerability
// creates. A source file of its own: its string, constant and vtable come
// before AShieldInvulnerability's "bad_alloc" in .rodata, and it reads no
// <new> (like Unk7F1EDF54.cpp and Unk7F1F31EC.cpp).
#include "game/TUnk7F1F2734.h"

TUnk7F1F2734::TUnk7F1F2734()
    : AShieldEffect(TString8("fx_invulnerabilityshieldimpact"), 1.0f)
{
    m_iUnkC = 0x41;
}

TUnk7F1F2734::~TUnk7F1F2734()
{
}
