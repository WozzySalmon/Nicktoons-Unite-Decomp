#ifndef GAME_APROPDOORTOGGLE_H
#define GAME_APROPDOORTOGGLE_H

#include "game/APropDoor.h"

// APropDoorToggle (0x1A0 bytes) has APropDoor as the parent of its TClass
// (the stub's APropDoorToggle::ms_oClass is built from APropDoor::ms_oClass).
// Its main vtable is lbl_8007B348: tools/vtdiff.py against APropDoor's
// lbl_8007A940 shows only slots 1, 11 and 43 changed, with no new slots.
// APropDoor already carries TUnk7F13ED24 at 0x150 (vtable pointer at 0x154)
// and APropDoor's override of that base's second virtual covers the second
// vtable; no extra bases or padding are needed here.
class APropDoorToggle : public APropDoor {
    TDECLARE_CLASS();

public:
    APropDoorToggle() __asm__("fn_7F140C20");
    virtual ~APropDoorToggle();                                     // slot 1
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F140CBC");              // slot 11
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) __asm__("fn_7F140D30");              // slot 43
};

#endif
