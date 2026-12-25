// Unit 0x7F1A255C-0x7F1A27C8 (was game/AActorWanda.cpp): AActorWanda
// (include/game/AActorWanda.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc", so the file includes it or a header
// that does.
#include "toshi/TRenderName.h"
#include "game/AActorWanda.h"
#include "toshi/TPString8Static.h"

// The pooled name is this unit's own TPString8Static at 0x8012C3D8.
static TPString8Static s_strActorWanda = "actor_wanda";

TDEFINE_CLASS(AActorWanda, AActorTokenMiniGame, 0x10000, 16);

AActorWanda::AActorWanda()
    : AActorTokenMiniGame(s_strActorWanda.m_oString)
{
    // The entity's name string at 0x8 is set to "wanda" after the pooled
    // name has been passed to the parent constructor.
    m_strActorName = "wanda";
}
