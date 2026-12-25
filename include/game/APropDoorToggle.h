#ifndef GAME_APROPDOORTOGGLE_H
#define GAME_APROPDOORTOGGLE_H

#include "game/APropDoor.h"

// APropDoorToggle (0x1A0 bytes) has APropDoor as the parent of its TClass
// (its ms_oClass is built from APropDoor::ms_oClass).
// Its main vtable is _vt.15APropDoorToggle: tools/vtdiff.py against APropDoor's
// _vt.9APropDoor shows only slots 1, 11 and 43 changed, with no new slots.
// APropDoor already carries ATriggerUtil at 0x150 (vtable pointer at 0x154)
// and APropDoor's override of that base's second virtual covers the second
// vtable; no extra bases or padding are needed here.
class APropDoorToggle : public APropDoor {
    TDECLARE_CLASS();

public:
    APropDoorToggle();
    virtual ~APropDoorToggle();                                     // slot 1
    virtual void Tick(TFLOAT a_fDeltaTime);              // slot 11
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData);              // slot 43
};

#endif
