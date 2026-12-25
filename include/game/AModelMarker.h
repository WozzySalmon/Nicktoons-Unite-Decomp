#ifndef GAME_AMODELMARKER_H
#define GAME_AMODELMARKER_H

#include "game/ATargetMarker.h"
#include "toshi/TPString8.h"

class AAnimatableObject;
class ANamedAnimation;

// A 0x40-byte marker (constructor AModelMarker::AModelMarker, vtable lbl_80055800) that
// shows an animated model (looked up by name) at its position. The player
// components create it with their kind and the name of the model
// (game/APossessMarkers.cpp: kind 0, "Interaction": kind 5 ...).
class AModelMarker : public ATargetMarker {
public:
    AModelMarker(TINT a_iKind, TPString8 a_oName, TFLOAT a_fSizeFactor);
    virtual ~AModelMarker();

    virtual void Reset();
    virtual void UpdateModel();
    virtual void SetShown(TINT a_iShown);

    // AModelMarker::CreateModel: creates the animated model.
    void CreateModel(TPString8 a_oName);
    // AModelMarker::CreateAnimation: adds a named animation to the model's set.
    void CreateAnimation();

    TFLOAT m_fSizeFactor;              // 0x30: the model's size factor
    AAnimatableObject *m_pAnimatable;  // 0x34
    ANamedAnimation *m_pDefaultAnimation;       // 0x38
};

#endif
