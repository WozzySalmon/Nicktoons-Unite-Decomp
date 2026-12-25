#ifndef GAME_AACTORSAM_H
#define GAME_AACTORSAM_H

#include "game/AActorTokenMiniGame.h"

// One of the actors of the mini-games (0x4c0 bytes). Its main vtable is
// _vt.9AActorSam, which differs from AActorTokenMiniGame's in three slots:
// the destructor and two inline functions. The code is in
// src/game/AActorSam.cpp.
class AActorSam : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AActorSam();
    virtual ~AActorSam();

    virtual void OnTalkIntro(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut); // copies m_fUnk28C to m_fUnk288
    virtual TINT GetPortrait(); // returns 0x1c
};

// Inline: the original emits these after the static initialiser.
inline AActorSam::~AActorSam() {}
inline TINT AActorSam::GetPortrait() { return 0x1c; }
inline void AActorSam::OnTalkIntro(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut) { m_fDelay = m_fStartTargetTimeDelay; }

#endif
