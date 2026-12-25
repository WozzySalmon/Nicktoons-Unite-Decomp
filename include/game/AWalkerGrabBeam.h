#ifndef GAME_AWALKERGRABBEAM_H
#define GAME_AWALKERGRABBEAM_H

#include "toshi/Defines.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"
#include "game/ALinearPair.h"
#include "game/AShadowManager.h"

class ANTWorldEntity;
class ANTCharEntity;

// The 0x90-byte "glow green" block the walker builds at +0x6F0: two models
// that follow a line, a third that marks the end of it and a pulsing particle
// effect. Constructor fn_7F1DB3D8, destructor fn_7F1DB770, the other
// functions are named after their addresses; the walker still calls the
// originals.
class AWalkerGrabBeam {
public:
    AWalkerGrabBeam(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                 TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3);
    ~AWalkerGrabBeam();
    void Fire(const TVector4 &a_rStart, ANTCharEntity *a_pOwner);
    void Update(const TVector4 &a_rVec, TFLOAT a_fDeltaTime);
    // Looks for the characters on the line to a_vTarget (three rays: the
    // middle and two to its sides) and tells the walker what it hit.
    void CheckCharactersOnLine(TVector4 a_vTarget);
    // Stretches the line models between the start and a_rTarget.
    void StretchModels(const TVector4 &a_rTarget, TFLOAT a_fDeltaTime);
    void UpdateBillboards();
    // TTRUE while the beam is on (AWalker's slot 11 tests it).
    TBOOL IsActive() const { return m_iPhase != 0; }

    TRef<AModelInstance> m_aoModels[2];  // 0x0
    ALinearPair m_aoValues[2];          // 0x8
    ANTWorldEntity *m_pOwner;            // 0x30
    TUINT8 m_aUnk34[0xC];                // 0x34..0x3F
    TVector4 m_vEnd;                   // 0x40
    APulsingTwinEffect m_oEffect;              // 0x50
    TINT m_iPhase;                       // 0x7C
    TFLOAT m_fPhaseTime;                     // 0x80
    TINT m_iHasGrabbed;                       // 0x84
    TFLOAT m_fFadeDuration;                     // 0x88
    TRef<AModelInstance> m_oEnd;         // 0x8C
};

#endif
