#ifndef GAME_AWATERMARKERS_H
#define GAME_AWATERMARKERS_H

#include "game/ATargetMarkers.h"

// A player component (vtable lbl_80056070, constructor fn_7F08B260): it
// marks the water props the player can spray.
class AWaterMarkers : public ATargetMarkers {
public:
    AWaterMarkers(ANTWorldEntity *a_pOwner);
    virtual ~AWaterMarkers();

    virtual TINT GetMarkerSlot();
    virtual void *CreateMarker();
    virtual TINT GetMode();
    virtual TINT MarksOwner();
    virtual TINT GetMaxTargets();
    virtual TFLOAT GetRange();
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

// The original emits these three after the static initialiser, in this order.
inline TINT AWaterMarkers::GetMaxTargets() { return 1; }
inline TINT AWaterMarkers::MarksOwner() { return 0; }
inline TINT AWaterMarkers::GetMarkerSlot() { return 3; }

#endif
