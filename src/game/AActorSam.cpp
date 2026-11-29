// Unit 0x7F1A0E30-0x7F1A1094 (was game/Unk7F1A0E30.cpp): AActorSam
// (include/game/AActorSam.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x80090C50), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "game/AActorSam.h"
#include "toshi/TPString8Static.h"

// The pooled name is this unit's own TPString8Static at 0x8012C2DC.
// symbols.txt calls it s_strActorSam after link_unit.py renamed the label.
static TPString8Static s_strActorSam = "actor_sam";

TDEFINE_CLASS(AActorSam, AActorTokenMiniGame, 0x10000, 16);

AActorSam::AActorSam()
    : AActorTokenMiniGame(s_strActorSam.m_oString)
{
}
