// Unit 0x7F0D3674-0x7F0D38A4: ADoomsdayTrooperShieldedUW.

#include <new>
// No code here uses these strings, but the original's .rodata starts with
// "bad_alloc" and TRenderName.h's message (checked byte for byte).
#include "toshi/TRenderName.h"
#include "game/ADoomsdayTrooperShieldedUW.h"

TDEFINE_CLASS(ADoomsdayTrooperShieldedUW, ADoomsdayTrooperShielded, 0x10000, 16);

ADoomsdayTrooperShieldedUW::ADoomsdayTrooperShieldedUW()
    : ADoomsdayTrooperShielded(1)
{
}

// After the static initialiser, in the original's emission order.
inline ADoomsdayTrooperShieldedUW::~ADoomsdayTrooperShieldedUW() {}

inline TINT ADoomsdayTrooperShieldedUW::GetEnemyType() { return 9; }
