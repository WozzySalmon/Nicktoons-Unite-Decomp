#ifndef GAME_TUNK7F08B260_H
#define GAME_TUNK7F08B260_H

#include "game/TUnk7F08861C.h"

// A player component (vtable lbl_80056070, constructor fn_7F08B260): it
// marks the water props the player can spray.
class TUnk7F08B260 : public TUnk7F08861C {
public:
    TUnk7F08B260(ANTWorldEntity *a_pOwner) __asm__("fn_7F08B260");
    virtual ~TUnk7F08B260();

    virtual TINT GetMarkerSlot();
    virtual void *CreateMarker();
    virtual TINT GetMode();
    virtual TINT MarksOwner();
    virtual TINT GetMaxTargets();
    virtual TFLOAT GetRange();
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

// The original emits these three after the static initialiser, in this order.
inline TINT TUnk7F08B260::GetMaxTargets() { return 1; }
inline TINT TUnk7F08B260::MarksOwner() { return 0; }
inline TINT TUnk7F08B260::GetMarkerSlot() { return 3; }

#endif
