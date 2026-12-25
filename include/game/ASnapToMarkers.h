#ifndef GAME_ASNAPTOMARKERS_H
#define GAME_ASNAPTOMARKERS_H

#include "game/ATargetMarkers.h"

// A player component (vtable _vt.14ASnapToMarkers, constructor ASnapToMarkers::ASnapToMarkers).
class ASnapToMarkers : public ATargetMarkers {
public:
    ASnapToMarkers(ANTWorldEntity *a_pOwner);
    virtual ~ASnapToMarkers();

    virtual TINT GetMarkerSlot() { return 5; }
    virtual void *CreateMarker();
    virtual TINT GetMode();
    virtual TINT GetMaxTargets() { return 1; }
    virtual TFLOAT GetRange() { return 0.1f; }
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

#endif
