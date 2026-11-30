// Unit 0x7F1F34B4-0x7F1F3524: TUnk7F1F34B4, the "fx_ttshieldimpact" effect
// (include/game/TUnk7F1F34B4.h) that AShieldCalamitous creates. A source
// file of its own: its "bad_alloc", string, constant and vtable come before
// the next file's "bad_alloc" in .rodata (as game/Unk7F1F31EC.cpp before
// AShieldCrockerValve).
#include <new>
#include "game/TUnk7F1F34B4.h"

// Stripped by the original linker; defined here, before the destructor, its
// string and 1.0f come before the vtable.
TUnk7F1F34B4::TUnk7F1F34B4()
    : TUnk7F1ED53C(TString8("fx_ttshieldimpact"), 1.0f)
{
}

TUnk7F1F34B4::~TUnk7F1F34B4()
{
}

void TUnk7F1F34B4::Unk7F1ED9E0(const TVector4 &a_rPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    TUnk7F1ED53C::Unk7F1ED9E0(a_rPosition, a_pUnk, a_pUnk2);
}

void TUnk7F1F34B4::Unk7F1EDCD8(TFLOAT a_fDeltaTime)
{
    TUnk7F1ED53C::Unk7F1EDCD8(a_fDeltaTime);
}
