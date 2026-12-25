// Unit 0x7F1412E4-0x7F14152C (was game/APropDoorTriggerOnce.cpp):
// APropDoorTriggerOnce (include/game/APropDoorTriggerOnce.h).

#include <new>
// TRenderName.h has an unused inline function with the "[ERROR]" string
// that the original emits after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropDoorTriggerOnce.h"

TDEFINE_CLASS(APropDoorTriggerOnce, APropDoor, 0x10000, 16);

APropDoorTriggerOnce::APropDoorTriggerOnce() {}

APropDoorTriggerOnce::~APropDoorTriggerOnce() {}

void APropDoorTriggerOnce::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData) { APropDoor::Close(); }
