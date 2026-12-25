#ifndef GAME_ACLEFTMARKERS_H
#define GAME_ACLEFTMARKERS_H

#include "game/ATargetMarkers.h"

// A player component (vtable lbl_800558B0, constructor ACleftMarkers::ACleftMarkers): it
// marks the props the second player can interact with (valves and other
// interactable props).
class ACleftMarkers : public ATargetMarkers {
public:
    ACleftMarkers(ANTWorldEntity *a_pOwner);
    virtual ~ACleftMarkers();

    virtual TINT GetMarkerSlot() { return 4; }
    virtual void *CreateMarker();
    virtual TINT GetMode();
    virtual TFLOAT GetRange();
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

#endif
