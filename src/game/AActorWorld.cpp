// Unit 0x7F1A27C8-0x7F1A2A30 (was game/Unk7F1A27C8.cpp): AActorWorld
// (include/game/AActorWorld.h).

#include <new>
#include "game/AActorWorld.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(AActorWorld, ANTWorldEntityAnimated, 0x10000, 16);

AActorWorld::AActorWorld()
    : ANTWorldEntityAnimated(TPString8::Create(TStringPools::GetTPString8Pool(), "SS_combo_world"))
{
    SetVisible(1);
}

AActorWorld::~AActorWorld() {}
