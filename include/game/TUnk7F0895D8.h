#ifndef GAME_TUNK7F0895D8_H
#define GAME_TUNK7F0895D8_H

#include "game/TUnk7F08861C.h"

// A player component (vtable lbl_80055B80, constructor fn_7F0895D8): it
// marks the props the player can interact with.
class TUnk7F0895D8 : public TUnk7F08861C {
public:
    TUnk7F0895D8(ANTWorldEntity *a_pOwner) __asm__("fn_7F0895D8");
    virtual ~TUnk7F0895D8();

    virtual TINT GetMarkerSlot() { return 2; }
    virtual void *CreateMarker();
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

#endif
