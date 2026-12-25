// Unit 0x7F1A22EC-0x7F1A255C (was game/AActorTucker.cpp): AActorTucker
// (include/game/AActorTucker.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x80091864), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "game/AActorTucker.h"
#include "toshi/TPString8Static.h"

// The pooled name is this unit's own TPString8Static at 0x8012C39C.
static TPString8Static s_strActorTucker = "actor_tucker";

TDEFINE_CLASS(AActorTucker, AActorTokenMiniGame, 0x10000, 16);

AActorTucker::AActorTucker()
    : AActorTokenMiniGame(s_strActorTucker.m_oString)
{
}
