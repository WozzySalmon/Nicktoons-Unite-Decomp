#ifndef GAME_TUNK7F1EA950_H
#define GAME_TUNK7F1EA950_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"

class APlayerEntity;
class AParticle;

// The walker's chains (0x110 bytes, AWalker+0x780): three
// "walker_chains_orbit" particles circle the player the walker caught, each
// on its own tilted ring, until they run out or the player breaks free; then
// "walker_chains_explosion" plays. All instances share the emitter. The code
// is game/Unk7F1EA950.cpp.
class TUnk7F1EA950 {
public:
    TUnk7F1EA950();
    ~TUnk7F1EA950();

    // Catches a_pOwner: the chains appear on the next update.
    void Unk7F1EA9E4(APlayerEntity *a_pOwner);
    // Breaks the chains now.
    void Unk7F1EAA00();
    void Unk7F1EAA50(TFLOAT a_fDeltaTime);

    // Starts the chains spinning for a_fTime seconds at the given speeds.
    void StartChains(TFLOAT a_fTime, const TFLOAT *a_pSpeeds)
    {
        m_iUnkF4 = 2;
        m_fTimer = a_fTime;
        for (TINT i = 0; i < 3; i++)
            m_afSpeed[i] = a_pSpeeds[i];
    }
    // Moves the particles around the player.
    void Unk7F1EAD74(TFLOAT a_fDeltaTime);
    // Shortens the time left while breaking.
    void Unk7F1EB01C();
    // True while the chains hold someone (AWalker's death breaks them).
    TBOOL IsActive() const { return m_iUnkF4 != 0; }

    static const TFLOAT ms_afSpeeds[3];
    static const TFLOAT ms_afHeights[3];

    APlayerEntity *m_pOwner;   // 0x00
    TUINT8 m_aUnk04[0xC];      // 0x04..0x0F
    TMatrix44 m_aRings[3];     // 0x10: the particles follow these
    AParticle *m_apChains[3];  // 0xD0
    TFLOAT m_afAngle[3];       // 0xDC
    TFLOAT m_afSpeed[3];       // 0xE8: radians per second
    TINT m_iUnkF4;             // 0xF4: 0 off, 1 starting, 2 holding, 3 breaking
    TFLOAT m_fTimer;           // 0xF8
    TFLOAT m_fUnkFC;           // 0xFC
    TFLOAT m_fUnk100;          // 0x100
    TUINT8 m_aUnk104[0xC];     // 0x104..0x10F
};

#endif
