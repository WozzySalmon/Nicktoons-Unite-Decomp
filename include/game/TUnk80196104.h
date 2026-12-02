#ifndef GAME_TUNK80196104_H
#define GAME_TUNK80196104_H

#include "toshi/TSingleton.h"

class TUnk7F2AF838;

// Watches for a console reset (game/Unk7F2AF70C.cpp), 0xC bytes: AApplication
// makes it with its exit function, and the game's loading loops call
// Unk7F2AF7D0, which exits when the reset thread has seen the button
// pressed and released.
class TUnk80196104 : public TSingleton<TUnk80196104> {
public:
    TUnk80196104(void (*a_fnExit)());
    ~TUnk80196104();
    // Calls the exit function if a reset was seen; the argument is unused.
    void Unk7F2AF7D0(TINT a_iUnk);
    // Whether a reset was seen. Its callers pass 1, which it doesn't use.
    TBOOL Unk7F2AF814(TINT a_iUnk);

    void (*m_fnExit)();       // 0x4
    TUnk7F2AF838 *m_pThread;  // 0x8
};

#endif
