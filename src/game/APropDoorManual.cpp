// Unit 0x7F140904-0x7F140B88 (will be game/APropDoorManual.cpp):
// APropDoorManual (include/game/APropDoorManual.h).

#include <new>
// The original's .rodata has this header's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropDoorManual.h"

TDEFINE_CLASS(APropDoorManual, APropDoorToggle, 0x10000, 16);

APropDoorManual::APropDoorManual() : APropDoorToggle() {}

void APropDoorManual::Unk7F1409F0() { Unk7F13F9B4(); }
void APropDoorManual::Unk7F140A10() { Unk7F13F93C(); }
void APropDoorManual::Unk7F140A30() { Unk7F13FA20(); }
