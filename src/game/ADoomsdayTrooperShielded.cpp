// Unit 0x7F0D33B8-0x7F0D3674 (was game/Unk7F0D33B8.cpp): ADoomsdayTrooperShielded.

#include <new>
// No code here uses this string, but the original's .rodata has TRenderName's
// inline SetName message after "bad_alloc" (checked byte for byte).
#include "toshi/TRenderName.h"
#include "game/ADoomsdayTrooperShielded.h"

TDEFINE_CLASS(ADoomsdayTrooperShielded, ADoomsdayTrooper, 0x10000, 16);

ADoomsdayTrooperShielded::ADoomsdayTrooperShielded(TINT a_iUnk)
    : ADoomsdayTrooper(a_iUnk)
{
}

ADoomsdayTrooperShielded::~ADoomsdayTrooperShielded() {}

void ADoomsdayTrooperShielded::Unk7F0BCCC0(TINT a_iUnk) { ADoomsdayTrooper::Unk7F0BCCC0(a_iUnk); }
void ADoomsdayTrooperShielded::Unk7F082B5C(TFLOAT a_fDeltaTime) { ADoomsdayTrooper::Unk7F082B5C(a_fDeltaTime); }
void ADoomsdayTrooperShielded::Unk7F083414(void *a_pUnk, TINT a_iCount) { ADoomsdayTrooper::Unk7F083414(a_pUnk, a_iCount); }
void ADoomsdayTrooperShielded::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ADoomsdayTrooper::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
}

// After the static initialiser, in the original's emission order.
inline TINT ADoomsdayTrooperShielded::Unk7F0D17D0() { return 1; }
inline TINT ADoomsdayTrooperShielded::Unk145() { return 8; }
