// Unit 0x7F146A44-0x7F146CAC: APickupNickToken.
#include <new>
#include "toshi/TString8.h"
// The original's .rodata has TRenderName.h's unused inline function's
// strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APickupNickToken.h"

// GetClass and the four class functions come first in the original unit, so
// GCC names its static initialiser after GetClass.
TDEFINE_CLASS(APickupNickToken, APickupSolid, 0x10000, 16);

APickupNickToken::APickupNickToken()
    : APickupSolid(0x7C, TString8("nicktokenbronze", TNULL), 0.0f)
{
    m_uiUnk15C = 2;
}
