#ifndef GAME_TUNK7F087F70_H
#define GAME_TUNK7F087F70_H

#include "game/TUnk7F08861C.h"

// A player component (vtable lbl_800558B0, constructor fn_7F087F70): it
// marks the props the second player can interact with (valves and other
// interactable props).
class TUnk7F087F70 : public TUnk7F08861C {
public:
    TUnk7F087F70(ANTWorldEntity *a_pOwner) __asm__("fn_7F087F70");
    virtual ~TUnk7F087F70();

    virtual TINT GetMarkerSlot() { return 4; }
    virtual void *CreateMarker();
    virtual TINT GetMode();
    virtual TFLOAT GetRange();
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

#endif
