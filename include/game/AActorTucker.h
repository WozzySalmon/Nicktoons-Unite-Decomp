#ifndef GAME_AACTORTUCKER_H
#define GAME_AACTORTUCKER_H

#include "game/AActorTokenMiniGame.h"

// One of the actors of the mini-games (0x4c0 bytes). Its main vtable
// overrides AActorTokenMiniGame's destructor and slots 91, 93 and 96
// (the three inline functions below). The code is in
// src/game/AActorTucker.cpp.
class AActorTucker : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AActorTucker();
    virtual ~AActorTucker();

    virtual void OnTalkIntro(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut); // slot 91: copies m_fUnk28C to m_fUnk288
    virtual void OnTalkComplete(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut); // slot 93: stores 3 at 0x284
    virtual TINT GetPortrait(); // slot 96: returns 0x1d
};

// Inline: the original emits these after the static initialiser, in this
// order.
inline AActorTucker::~AActorTucker() {}
inline TINT AActorTucker::GetPortrait() { return 0x1d; }
inline void AActorTucker::OnTalkIntro(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut) { m_fDelay = m_fStartTargetTimeDelay; }
inline void AActorTucker::OnTalkComplete(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut) { m_iTalkState = 3; }

#endif
