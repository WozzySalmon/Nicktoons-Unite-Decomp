// Unit 0x7F19E62C-0x7F19E894 (was game/Unk7F19E62C.cpp): AActorCindy
// (include/game/AActorCindy.h).

#include <new>
#include "game/AActorCindy.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(AActorCindy, ANTWorldEntityAnimated, 0x10000, 16);

AActorCindy::AActorCindy()
    : ANTWorldEntityAnimated(TPString8::Create(TUnk80196050::GetTPString8Pool(), "SS_Cindy"))
{
    Unk7F08461C(1);
}

AActorCindy::~AActorCindy() {}
