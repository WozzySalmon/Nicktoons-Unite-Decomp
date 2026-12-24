// Unit 0x7F140904-0x7F140B88 (will be game/APropDoorManual.cpp):
// APropDoorManual (include/game/APropDoorManual.h).

#include <new>
// The original's .rodata has this header's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropDoorManual.h"

TDEFINE_CLASS(APropDoorManual, APropDoorToggle, 0x10000, 16);

APropDoorManual::APropDoorManual() : APropDoorToggle() {}

void APropDoorManual::CloseManually() { Close(); }
void APropDoorManual::OpenManually() { Open(); }
void APropDoorManual::CloseManuallyAtOnce() { CloseAtOnce(); }
