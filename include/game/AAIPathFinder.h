#ifndef GAME_AAIPATHFINDER_H
#define GAME_AAIPATHFINDER_H

#include "game/ANTEntityComponent.h"

// Placeholder for the path finder component (0x30 bytes); its TClass is
// registered in game/Unk7F1BE4B8.cpp, which is still the original's code.
// AGhostRat finds it in its component list in its constructor.
class AAIPathFinder : public ANTEntityComponent {
public:
    static TClass ms_oClass;

    TUINT8 m_aUnk18[0x4]; // 0x18..0x1B
    TINT m_iUnk1C;        // 0x1C: set to 4 by AGhostRat's constructor
};

#endif
