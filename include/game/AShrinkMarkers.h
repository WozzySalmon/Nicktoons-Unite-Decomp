#ifndef GAME_ASHRINKMARKERS_H
#define GAME_ASHRINKMARKERS_H

#include "game/ATargetMarkers.h"

// A player component (vtable lbl_80055E28, constructor fn_7F08A78C).
class AShrinkMarkers : public ATargetMarkers {
public:
    AShrinkMarkers(ANTWorldEntity *a_pOwner);
    virtual ~AShrinkMarkers();

    virtual TINT GetMarkerSlot();
    virtual void *CreateMarker();
    virtual TINT GetMode();
    virtual TINT GetMaxTargets();
    virtual TINT GetNumMarkers();
    virtual TFLOAT GetRange();
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

#endif
