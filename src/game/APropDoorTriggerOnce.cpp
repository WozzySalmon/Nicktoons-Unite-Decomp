// Unit 0x7F1412E4-0x7F14152C (was game/Unk7F1412E4.cpp):
// APropDoorTriggerOnce (include/game/APropDoorTriggerOnce.h).

#include <new>
// TRenderName.h has an unused inline function with the "[ERROR]" string
// that the original emits after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropDoorTriggerOnce.h"

TDEFINE_CLASS(APropDoorTriggerOnce, APropDoor, 0x10000, 16);

APropDoorTriggerOnce::APropDoorTriggerOnce() {}

APropDoorTriggerOnce::~APropDoorTriggerOnce() {}

void APropDoorTriggerOnce::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) { APropDoor::Unk7F13F9B4(); }
