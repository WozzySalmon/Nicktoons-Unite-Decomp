#ifndef GAME_AGUIAUDIOCONTEXT_H
#define GAME_AGUIAUDIOCONTEXT_H

#include "toshi/TGUIAudioContext.h"

// Plays the sounds of the TGUI screens (as in OpenBarnyard). The code is in
// src/game/AGUIAudioContext.cpp.
class AGUIAudioContext : public TGUIAudioContext {
    TDECLARE_CLASS();

public:
    AGUIAudioContext();
    virtual ~AGUIAudioContext() {}

    // Plays a sound when the sound manager exists and the ID is not negative.
    virtual void PlaySound(TINT16 a_iSoundID);
};

#endif
