#ifndef GAME_AACTORWANDA_H
#define GAME_AACTORWANDA_H

#include "game/AActorTokenMiniGame.h"

// The Wanda actor of the mini-games (0x4c0 bytes). Its main vtable is
// _vt.11AActorWanda, which differs from AActorTokenMiniGame's in the destructor
// and slots 84 and 97 (tools/vtdiff.py). The code is in
// src/game/AActorWanda.cpp.
class AActorWanda : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AActorWanda();
    virtual ~AActorWanda();

    virtual void PlayTalkAnimation(); // slot 84
    virtual TINT Unk7F1A2768(); // slot 97
};

// Inline: the original emits these after the static initialiser.
inline AActorWanda::~AActorWanda() {}
inline void AActorWanda::PlayTalkAnimation() {}
inline TINT AActorWanda::Unk7F1A2768() { return 1; }

#endif
