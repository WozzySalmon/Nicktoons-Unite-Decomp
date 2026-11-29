// Unit 0x7F0E7EE0-0x7F0E81A0 (was game/Unk7F0E7EE0.cpp):
// AJellyFishHarvesterBottom (include/game/AJellyFishHarvesterBottom.h).

#include <new>
#include "game/AJellyFishHarvesterBottom.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(AJellyFishHarvesterBottom, ANTWorldEntityAnimated, 0x10000, 16);

AJellyFishHarvesterBottom::AJellyFishHarvesterBottom()
    : ANTWorldEntityAnimated(TPString8::Create(TUnk80196050::GetTPString8Pool(), "jellyfishharvesterbase"))
{
}

AJellyFishHarvesterBottom::~AJellyFishHarvesterBottom() {}

void AJellyFishHarvesterBottom::Unk7F0E804C(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        Unk7F08461C(1);
    } else {
        Unk7F08461C(0);
    }
}
