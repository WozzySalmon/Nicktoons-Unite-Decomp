#ifndef GAME_AACTORPATRICK_H
#define GAME_AACTORPATRICK_H

#include "game/AActorTokenMiniGame.h"

// One of the actors of the mini-games (0x4d0 bytes, alignment 16). Its
// main vtable differs from AActorTokenMiniGame's (_vt.19AActorTokenMiniGame) in slots
// 1, 11, 86 and 96 (tools/vtdiff.py against _vt.19AActorTokenMiniGame). The
// constructor names it "patrick" and starts m_fIdleTime at 0.0f. Slot 86
// plays "follow_me" or "idle_lp" and gives the timer a random value in
// [0.5, 2.0); slot 11 counts the timer down and calls the parent.
class AActorPatrick : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AActorPatrick();
    virtual ~AActorPatrick();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PlayIdleAnimation();                   // slot 86
    virtual TINT GetPortrait();                   // slot 96

    TFLOAT m_fIdleTime;          // 0x4C0
    TUINT8 m_aUnk4C4[0xC];     // 0x4C4..0x4CF, to keep the TClass size at 0x4D0
};

// Inline: the original emits these after the static initialiser, in this
// order.
inline AActorPatrick::~AActorPatrick() {}
inline TINT AActorPatrick::GetPortrait() { return 0x21; }

#endif
