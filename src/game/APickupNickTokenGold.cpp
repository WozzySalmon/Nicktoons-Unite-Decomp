// Unit 0x7F146CAC-0x7F146F14: APickupNickTokenGold.
#include <new>
#include "toshi/TString8.h"
// The original's .rodata has TRenderName.h's unused inline function's
// strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APickupNickTokenGold.h"

// GetClass and the four class functions come first in the original unit, so
// GCC names its static initialiser after GetClass.
TDEFINE_CLASS(APickupNickTokenGold, APickupSolid, 0x10000, 16);

APickupNickTokenGold::APickupNickTokenGold()
    : APickupSolid(0x7E, TString8("nicktokengold", TNULL), 0.0f)
{
    m_uiUnk15C = 2;
}
