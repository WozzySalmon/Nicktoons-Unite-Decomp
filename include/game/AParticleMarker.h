#ifndef GAME_APARTICLEMARKER_H
#define GAME_APARTICLEMARKER_H

#include "game/ATargetMarker.h"
#include "game/AKeyframedPair.h"
#include "toshi/TPString8.h"

class AModelInstance;

// A 0x70-byte marker (constructor AParticleMarker::AParticleMarker, vtable _vt.15AParticleMarker):
// a model whose size is the camera distance scale times an animated value (the curve
// at 0x30 runs through `count` evenly spaced keys of 0). The "prop_wspray"
// player component's sibling in game/ACharacterVoice.cpp creates it.
class AParticleMarker : public ATargetMarker {
public:
    AParticleMarker(TINT a_iKind, TPString8 a_oName, TINT a_iCount, TFLOAT a_fDuration, TFLOAT a_fScale);
    virtual ~AParticleMarker();

    virtual void Reset();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateModel();
    virtual void SetShown(TINT a_iShown);

    // AParticleMarker::CreateIconModel: creates the model.
    void CreateIconModel(TPString8 a_oName);

    AKeyframedPair m_oCurve;     // 0x30..0x5F
    TFLOAT m_fScale;           // 0x60
    AModelInstance *m_pMarkerModel;  // 0x64
};

#endif
