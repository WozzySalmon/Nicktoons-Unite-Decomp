// Unit 0x7F146F14-0x7F14717C: APickupNickTokenSilver.
#include <new>
#include "toshi/TString8.h"
// The original's .rodata has TRenderName.h's unused inline function's
// strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APickupNickTokenSilver.h"

// GetClass and the four class functions come first in the original unit, so
// GCC names its static initialiser after GetClass.
TDEFINE_CLASS(APickupNickTokenSilver, APickupSolid, 0x10000, 16);

APickupNickTokenSilver::APickupNickTokenSilver()
    : APickupSolid(0x7D, TString8("nicktokensilver", TNULL), 0.0f)
{
    m_uiUnk15C = 2;
}
