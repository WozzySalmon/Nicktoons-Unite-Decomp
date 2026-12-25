#ifndef GAME_AHUDSHOWNSTATE_H
#define GAME_AHUDSHOWNSTATE_H

#include "toshi/TSingleton.h"

// The singleton whose pointer is at AHudShownState::ms_pSingleton: 0x10 bytes, the
// TSingleton base at 0 and the vtable pointer at 0xC. Its constructor and
// deleting destructor are in src/game/Unk7F015928.cpp.
class AHudShownState : public TSingleton<AHudShownState> {
public:
    AHudShownState();
    virtual ~AHudShownState();

    TINT m_iPictureShown; // 0x4
    TINT m_iCounterShown; // 0x8
};

#endif
