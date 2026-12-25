#ifndef GAME_AINTERACTIONMARKERS_H
#define GAME_AINTERACTIONMARKERS_H

#include "game/ATargetMarkers.h"

// A player component (vtable _vt.19AInteractionMarkers, constructor
// AInteractionMarkers::AInteractionMarkers): it marks the props the player can interact with.
class AInteractionMarkers : public ATargetMarkers {
public:
    AInteractionMarkers(ANTWorldEntity *a_pOwner);
    virtual ~AInteractionMarkers();

    virtual TINT GetMarkerSlot() { return 2; }
    virtual void *CreateMarker();
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

#endif
