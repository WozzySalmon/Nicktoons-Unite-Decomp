#ifndef GAME_TUNK7F1E5D34_H
#define GAME_TUNK7F1E5D34_H

#include "game/ANTWorldEntity.h"
#include "toshi/T2Array.h"
#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"

class AParticle;

// The dizzy stars over a character's head (0xE0 bytes): five "head_stars"
// particles in two rings and two "head_stars_orbit" particles, each ring
// swinging and spinning around the head bone ("ch_main_locator", or
// "c_head" turned by pi/2 when there is none). The two particle emitters
// are shared by every instance. The code is game/Unk7F1E5D34.cpp.
class TUnk7F1E5D34 {
public:
    TUnk7F1E5D34(ANTWorldEntity *a_pOwner, TFLOAT a_fHeight);
    ~TUnk7F1E5D34();

    // Takes the particles (making the shared emitters first if needed).
    void Unk7F1E5FF8();
    // Gives the particles back (and the emitters, by the last user).
    void Unk7F1E6144();
    // Moves the stars.
    void Unk7F1E621C(TFLOAT a_fDeltaTime);

    // The stars' positions in their rings, before scaling.
    static const TFLOAT ms_afStarDirections[5 * 4];

    ANTWorldEntity *m_pOwner;     // 0x00
    T2Array<AParticle *, 5> m_apStars; // 0x04: rings of 3 and 2
    TINT m_iUnk18;                // 0x18: 1 while showing
    TUINT8 m_aUnk1C[0x4];         // 0x1C
    TMatrix44 m_aRings[2];        // 0x20: the orbit particles' transforms
    TINT m_iHeadBone;             // 0xA0: "c_head"
    TINT m_iLocatorBone;          // 0xA4: "ch_main_locator", -1 if none
    TFLOAT m_fHeight;             // 0xA8: the stars' height without a locator
    AParticle *m_apOrbits[2];     // 0xAC
    TFLOAT m_afSwing[2];          // 0xB4
    TFLOAT m_afSpin[2];           // 0xBC
    TFLOAT m_afTwist[2];          // 0xC4
    TFLOAT m_afSwingDir[2];       // 0xCC
    TUINT8 m_aUnkD4[0xC];         // 0xD4
};

#endif
