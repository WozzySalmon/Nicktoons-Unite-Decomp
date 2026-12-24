#ifndef GAME_TUNK7F08AB2C_H
#define GAME_TUNK7F08AB2C_H

#include "game/TUnk7F08861C.h"

// A player component (vtable lbl_80055ED8, constructor fn_7F08AB2C).
class TUnk7F08AB2C : public TUnk7F08861C {
public:
    TUnk7F08AB2C(ANTWorldEntity *a_pOwner) __asm__("fn_7F08AB2C");
    virtual ~TUnk7F08AB2C();

    virtual TINT GetMarkerSlot() { return 5; }
    virtual void *CreateMarker();
    virtual TINT GetMode();
    virtual TINT GetMaxTargets() { return 1; }
    virtual TFLOAT GetRange() { return 0.1f; }
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

#endif
