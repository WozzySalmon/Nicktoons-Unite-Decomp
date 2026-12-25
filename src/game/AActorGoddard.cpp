// Unit 0x7F19FF80-0x7F1A01E8 (was game/AActorGoddard.cpp): AActorGoddard
// (include/game/AActorGoddard.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x8008FDB0), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "game/AActorGoddard.h"
#include "toshi/TPString8Static.h"
#include "toshi/TString8.h"

// The pooled name is this unit's own TPString8Static at 0x8012C1E0.
static TPString8Static s_strActorGoddard = "actor_goddard";

TDEFINE_CLASS(AActorGoddard, AActorTokenMiniGame, 0x10000, 16);

AActorGoddard::AActorGoddard()
    : AActorTokenMiniGame(s_strActorGoddard.m_oString)
{
    m_strActorName = "Goddard";
}
