#ifndef GAME_AACTORSANDY_H
#define GAME_AACTORSANDY_H

#include "game/AActorTokenMiniGame.h"

// One of the actors of the mini-games (0x4c0 bytes). Its vtables are at
// 0x14 (lbl_80091078), 0x18 (lbl_80091388) and 0x154 (lbl_80091058).
// tools/vtdiff.py against AActorTokenMiniGame's lbl_800914F8 shows three
// changed slots: the destructor, slot 94 (which pushes an ASSeqState named
// "L5_CS2") and slot 96 (which returns 0x17). The code is in
// src/game/AActorSandy.cpp.
class AActorSandy : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AActorSandy();
    virtual ~AActorSandy();

    virtual void OnTalkFinished(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 94
    virtual TINT Unk7F1A228C(); // slot 96
};

// Inline: the original emits these after the static initialiser.
inline AActorSandy::~AActorSandy() {}
inline TINT AActorSandy::Unk7F1A228C() { return 0x17; }

#endif
