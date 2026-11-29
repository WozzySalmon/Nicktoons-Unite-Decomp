// Unit 0x7F19FD18-0x7F19FF80 (was game/Unk7F19FD18.cpp): AActorGary
// (include/game/AActorGary.h).

#include <new>
#include "game/AActorGary.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(AActorGary, ANTWorldEntityAnimated, 0x10000, 16);

AActorGary::AActorGary()
    : ANTWorldEntityAnimated(TPString8::Create(TUnk80196050::GetTPString8Pool(), "SS_gary"))
{
    Unk7F08461C(1);
}

AActorGary::~AActorGary() {}
