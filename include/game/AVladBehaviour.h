#ifndef GAME_AVLADBEHAVIOUR_H
#define GAME_AVLADBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/ABossData.h"

// Vlad's enemy behaviour (0x120 bytes, like its parent). The code is in
// src/game/AVladBehaviour.cpp: slot 14 picks a Vlad schedule, slot 35 passes
// a player contact on to a schedule, slot 67 counts nearby ghost guards and
// slot 29 returns the search radius from the shared object at 0x80195B1C.
class AVladBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AVladBehaviour();
    virtual ~AVladBehaviour(); // slot 3

    virtual void SelectSchedule(); // slot 14
    virtual TFLOAT GetSightRange(); // slot 29
    virtual void HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition); // slot 35
    virtual TINT CountEnemiesNear(); // slot 67
};

// The inline override is emitted after this unit's static initialiser.
inline TFLOAT AVladBehaviour::GetSightRange() { return ABossData::ms_pSingleton->m_pSightRanges->m_fVlad; }

#endif
