// Unit 0x7F1F4734-0x7F1F4810: TUnk7F1F4734, the "fx_ttshieldimpact" effect
// (include/game/TUnk7F1F4734.h) that AShieldCalamitousCrocker and
// AShieldCalamitousPlankton create. The next unit is TUnk7F1F4810.
#include <new>
#include "game/TUnk7F1F4734.h"

// The linker removed a function that returned 0.0f; its constant stays in
// .rodata between "bad_alloc" and the effect's name.
static TSTRIPPED TFLOAT Unk7F1F4734_StrippedZero()
{
    return 0.0f;
}

TUnk7F1F4734::TUnk7F1F4734()
    : AShieldEffect(TString8("fx_ttshieldimpact", TNULL), 1.0f)
{
}

TUnk7F1F4734::~TUnk7F1F4734()
{
}

void TUnk7F1F4734::Start(const TVector4 &a_rcPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    AShieldEffect::Start(a_rcPosition, a_pUnk, a_pUnk2);
}

void TUnk7F1F4734::Update(TFLOAT a_fDeltaTime)
{
    AShieldEffect::Update(a_fDeltaTime);
}
