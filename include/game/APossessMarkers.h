#ifndef GAME_APOSSESSMARKERS_H
#define GAME_APOSSESSMARKERS_H

#include "game/ATargetMarkers.h"
#include "game/ANTWorldEntity.h"

// A player component (vtable _vt.15APossessMarkers, constructor APossessMarkers::APossessMarkers).
class APossessMarkers : public ATargetMarkers {
public:
    APossessMarkers(ANTWorldEntity *a_pOwner);
    virtual ~APossessMarkers();

    virtual TINT GetMarkerSlot();
    virtual void *CreateMarker();
    virtual TINT GetMode();
    virtual TINT GetMaxTargets() { return 1; }
    virtual TFLOAT GetRange() { return GetOwner()->m_fEntityRadius + 0.75f; }
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

// Emitted after Unk7 and Unk9 in the original.
inline TINT APossessMarkers::GetMarkerSlot() { return 0; }

#endif
