#ifndef GAME_TRESETMONITOR_H
#define GAME_TRESETMONITOR_H

#include "toshi/TSingleton.h"

class TResetThread;

// Watches for a console reset (game/TResetMonitor.cpp), 0xC bytes: AApplication
// makes it with its exit function, and the game's loading loops call
// CheckReset, which exits when the reset thread has seen the button
// pressed and released.
class TResetMonitor : public TSingleton<TResetMonitor> {
public:
    TResetMonitor(void (*a_fnExit)());
    ~TResetMonitor();
    // Calls the exit function if a reset was seen; the argument is unused.
    void CheckReset(TINT a_iUnk);
    // Whether a reset was seen. Its callers pass 1, which it doesn't use.
    TBOOL IsReset(TINT a_iUnk);

    void (*m_fnExit)();       // 0x4
    TResetThread *m_pThread;  // 0x8
};

#endif
