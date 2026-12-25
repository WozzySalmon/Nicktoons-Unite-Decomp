#ifndef GAME_AACTORSANDY_H
#define GAME_AACTORSANDY_H

#include "game/AActorTokenMiniGame.h"

// One of the actors of the mini-games (0x4c0 bytes). Its vtables are at
// 0x14 (_vt.11AActorSandy), 0x18 (_vt.11AActorSandy.7TObject) and 0x154
// (_vt.11AActorSandy.12ATriggerUtil). tools/vtdiff.py against AActorTokenMiniGame's
// _vt.19AActorTokenMiniGame shows three changed slots: the destructor, slot 94 (which pushes an
// ASSeqState named "L5_CS2") and slot 96 (which returns 0x17). The code is in
// src/game/AActorSandy.cpp.
class AActorSandy : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AActorSandy();
    virtual ~AActorSandy();

    virtual void OnTalkFinished(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut); // slot 94
    virtual TINT GetPortrait(); // slot 96
};

// Inline: the original emits these after the static initialiser.
inline AActorSandy::~AActorSandy() {}
inline TINT AActorSandy::GetPortrait() { return 0x17; }

#endif
