// Unit 0x7F0E7EE0-0x7F0E81A0 (was game/AJellyFishHarvesterBottom.cpp):
// AJellyFishHarvesterBottom (include/game/AJellyFishHarvesterBottom.h).

#include <new>
#include "game/AJellyFishHarvesterBottom.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(AJellyFishHarvesterBottom, ANTWorldEntityAnimated, 0x10000, 16);

AJellyFishHarvesterBottom::AJellyFishHarvesterBottom()
    : ANTWorldEntityAnimated(TPString8::Create(TStringPools::GetTPString8Pool(), "jellyfishharvesterbase"))
{
}

AJellyFishHarvesterBottom::~AJellyFishHarvesterBottom() {}

void AJellyFishHarvesterBottom::Show(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        SetVisible(1);
    } else {
        SetVisible(0);
    }
}
