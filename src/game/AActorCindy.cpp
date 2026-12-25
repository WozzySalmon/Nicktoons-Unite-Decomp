// Unit 0x7F19E62C-0x7F19E894 (was game/AActorCindy.cpp): AActorCindy
// (include/game/AActorCindy.h).

#include <new>
#include "game/AActorCindy.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(AActorCindy, ANTWorldEntityAnimated, 0x10000, 16);

AActorCindy::AActorCindy()
    : ANTWorldEntityAnimated(TPString8::Create(TStringPools::GetTPString8Pool(), "SS_Cindy"))
{
    SetVisible(1);
}

AActorCindy::~AActorCindy() {}
