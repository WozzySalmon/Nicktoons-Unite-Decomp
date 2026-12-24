// Unit 0x7F1F0CBC-0x7F1F0D68: TUnk7F1F0CBC, the "fx_dpshieldimpact" effect
// the shields create (include/game/TUnk7F1F0CBC.h).
#include <new>
#include "game/AShieldDanny.h" // its stripped inline adds the "" after "bad_alloc"
#include "game/TUnk7F1F0CBC.h"

TUnk7F1F0CBC::TUnk7F1F0CBC(TFLOAT a_fUnk)
    : AShieldEffect(TString8("fx_dpshieldimpact"), a_fUnk)
{
    m_iUnkC = 0x44;
}

TUnk7F1F0CBC::~TUnk7F1F0CBC()
{
}
