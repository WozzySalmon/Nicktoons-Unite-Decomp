// Unit 0x7F0D33B8-0x7F0D3674 (was game/ADoomsdayTrooperShielded.cpp): ADoomsdayTrooperShielded.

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

void ADoomsdayTrooperShielded::Reset(TINT a_iOpaque) { ADoomsdayTrooper::Reset(a_iOpaque); }
void ADoomsdayTrooperShielded::Tick(TFLOAT a_fDeltaTime) { ADoomsdayTrooper::Tick(a_fDeltaTime); }
void ADoomsdayTrooperShielded::UpdateVisibility(void *a_pPlanes, TINT a_iCount) { ADoomsdayTrooper::UpdateVisibility(a_pPlanes, a_iCount); }
void ADoomsdayTrooperShielded::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    ADoomsdayTrooper::HandleMessage(a_pSender, a_iMessage, a_pPosition);
}

// After the static initialiser, in the original's emission order.
inline TINT ADoomsdayTrooperShielded::IsShieldedType() { return 1; }
inline TINT ADoomsdayTrooperShielded::GetEnemyType() { return 8; }
