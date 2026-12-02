#ifndef GAME_TUNK7F2AF838_H
#define GAME_TUNK7F2AF838_H

#include "toshi/TThread.h"

// The reset-button thread (game/Unk7F2AF838.cpp), 0x338 bytes: Main polls
// fn_8001954C (the SDK's reset button state) every 20 ms until the button
// has been pressed and released, then sets m_bReset.
class TUnk7F2AF838 : public TThread {
public:
    TUnk7F2AF838();
    virtual ~TUnk7F2AF838();
    virtual void Main();

    void Start();
    TBOOL IsReset();

    TBOOL m_bPressed; // 0x330
    TBOOL m_bReset;   // 0x334
};

#endif
