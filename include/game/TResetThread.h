#ifndef GAME_TRESETTHREAD_H
#define GAME_TRESETTHREAD_H

#include "toshi/TThread.h"

// The reset-button thread (game/TResetThread.cpp), 0x338 bytes: Main polls
// OSGetResetButtonState (the SDK's reset button state) every 20 ms until the button
// has been pressed and released, then sets m_bReset.
class TResetThread : public TThread {
public:
    TResetThread();
    virtual ~TResetThread();
    virtual void Main();

    void Start();
    TBOOL IsReset();

    TBOOL m_bPressed; // 0x330
    TBOOL m_bReset;   // 0x334
};

#endif
