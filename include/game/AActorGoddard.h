#ifndef GAME_AACTORGODDARD_H
#define GAME_AACTORGODDARD_H

#include "game/AActorTokenMiniGame.h"

// One of the actors of the mini-games (0x4c0 bytes, no data of its own). Its
// main vtable differs from AActorTokenMiniGame's in the destructor and slot
// 96, both inline; the code is in src/game/AActorGoddard.cpp.
class AActorGoddard : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AActorGoddard();
    virtual ~AActorGoddard();

    virtual TINT GetPortrait(); // slot 96: returns 0x22
};

inline AActorGoddard::~AActorGoddard() {}
inline TINT AActorGoddard::GetPortrait() { return 0x22; }

#endif
