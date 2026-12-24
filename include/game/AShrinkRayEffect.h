#ifndef GAME_ASHRINKRAYEFFECT_H
#define GAME_ASHRINKRAYEFFECT_H

#include "toshi/Defines.h"
#include "toshi/T2Array.h"
#include "toshi/TVector4.h"
#include "game/AShadowManager.h"

class ANTWorldEntity;
class AShrinkRayEffect;

// One beam of the shrink ray: a line effect (ALineEffect) with the index
// of the beam it starts from (-1: the ray's own target) at 0xA0 and the
// character it hits at 0xA4 (0xB0 bytes). The constructor sets the effect up
// with the "fx_shrinkray" models.
class AShrinkRayBeam {
public:
    AShrinkRayBeam();

    ALineEffect m_oBeam;     // 0x00

    TINT m_iParentBeam;            // 0xA0: the beam it starts from, or -1
    ANTWorldEntity *m_pHitCharacter; // 0xA4: the character it hits
    TUINT8 m_aUnkA8[8];       // 0xA8..0xAF
};

// A hit from a character the shrink ray found: where it starts.
struct TUnk7F1E28BCCandidate {
    TINT m_iIndex;      // 0x00: the beam it starts from, or -1
    TUINT8 m_aUnk04[0xC];
    TVector4 m_vPos;    // 0x10
};

// The shrink ray's effect (0x2E8 bytes, code in game/AShrinkRayEffect.cpp): up to
// four beams that jump from the ray's target to the nearest characters,
// and again from them, to shrink them.
class AShrinkRayEffect {
public:
    AShrinkRayEffect();
    virtual ~AShrinkRayEffect();

    // Starts the ray at a_rTarget (nothing happens if it is already on).
    void Start(const TVector4 &a_rTarget);
    void Update(TFLOAT a_fDeltaTime);
    void UpdateSpread(TFLOAT a_fDeltaTime);
    // Starts beams towards the characters in range, at most a_iMax from each
    // candidate. Returns TTRUE if one was started.
    TBOOL SpreadBeams(TINT a_iMax);
    void ClearBeams();
    // Where beam a_iBeam ends.
    TVector4 GetBeamEnd(TINT a_iBeam);
    // Where beam a_iBeam starts (its character's position, lowered).
    TVector4 GetBeamStart(TINT a_iBeam);

    T2Array<AShrinkRayBeam, 4> m_aoBeams; // 0x000
    TINT m_iCount;             // 0x2C0: the beams in use
    TINT m_iState;             // 0x2C4: 0 off, 1 on
    TFLOAT m_fTimeLeft;          // 0x2C8: the time the ray has left
    TFLOAT m_fSearchTime;          // 0x2CC: the time until the next search
    TVector4 m_vTarget;        // 0x2D0
    TUINT8 *m_pWeapon;         // 0x2E0: the weapon; the character is told it is at +0x18
};

#endif
