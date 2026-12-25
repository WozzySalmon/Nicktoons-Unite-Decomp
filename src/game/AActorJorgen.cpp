// Unit 0x7F1A06D4-0x7F1A09D8 (was game/AActorJorgen.cpp): AActorJorgen
// (include/game/AActorJorgen.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x80090478), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "game/AActorJorgen.h"
#include "toshi/TPString8Static.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TVector4.h"

// The pooled name is this unit's own TPString8Static at 0x8012C24C.
// symbols.txt calls it s_strActorJorgen before link_unit.py renames the label.
static TPString8Static s_strActorJorgen = "actor_jorgen";

TDEFINE_CLASS(AActorJorgen, AActorTokenMiniGame, 0x10000, 16);

AActorJorgen::AActorJorgen()
    : AActorTokenMiniGame(s_strActorJorgen.m_oString)
{
    m_strActorName = "jorgen";
}

void AActorJorgen::PostCreate()
{
    AActorTokenMiniGame::PostCreate();

    TVector4 vUnk(0.8f, 1.25f, 0.8f, 1.0f);
    SetHalfSize(vUnk);
    m_pCollision->m_vHalfSize = vUnk;
}

// Stand-in: the original's .rodata has this -1.0f after the slot-35
// constants and before its vtables. The stripped function's code is removed
// by the build.
TSTRIPPED TFLOAT AActorJorgen::UnkStripped() { return -1.0f; }
