#ifndef GAME_TUNK7F08A78C_H
#define GAME_TUNK7F08A78C_H

#include "game/TUnk7F08861C.h"

// A player component (vtable lbl_80055E28, constructor fn_7F08A78C).
class TUnk7F08A78C : public TUnk7F08861C {
public:
    TUnk7F08A78C(ANTWorldEntity *a_pOwner) __asm__("fn_7F08A78C");
    virtual ~TUnk7F08A78C();

    virtual TINT GetMarkerSlot();
    virtual void *CreateMarker();
    virtual TINT GetMode();
    virtual TINT GetMaxTargets();
    virtual TINT GetNumMarkers();
    virtual TFLOAT GetRange();
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

#endif
