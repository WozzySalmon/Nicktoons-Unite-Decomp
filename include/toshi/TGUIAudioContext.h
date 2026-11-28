#ifndef TOSHI_TGUIAUDIOCONTEXT_H
#define TOSHI_TGUIAUDIOCONTEXT_H

#include "toshi/TObject.h"

// Plays the GUI's sounds; the game implements it (AGUIAudioContext). As in
// OpenBarnyard (TGUI/TGUIAudioContext.h); the code is in
// src/toshi/TGUIAudioContext.cpp.
class TGUIAudioContext : public TObject {
    TDECLARE_CLASS();

public:
    TGUIAudioContext();
    virtual ~TGUIAudioContext();

    // Plays a sound (an ID from TGUISoundFactory::GetSoundID); the name is
    // OpenBarnyard's guess.
    virtual void PlaySound(TINT16 a_iSoundID) = 0;
};

#endif
