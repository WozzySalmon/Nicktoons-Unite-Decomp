// Unit 0x7F19E3C4-0x7F19E62C (was game/Unk7F19E3C4.cpp): AActorCarl
// (include/game/AActorCarl.h).

#include <new>
#include "game/AActorCarl.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(AActorCarl, ANTWorldEntityAnimated, 0x10000, 16);

AActorCarl::AActorCarl()
    : ANTWorldEntityAnimated(TPString8::Create(TUnk80196050::GetTPString8Pool(), "SS_Carl"))
{
    Unk7F08461C(1);
}

AActorCarl::~AActorCarl() {}
