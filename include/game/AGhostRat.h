#ifndef GAME_AGHOSTRAT_H
#define GAME_AGHOSTRAT_H

#include "game/AEnemy.h"
#include "toshi/TVector3.h"

class AAIBehaviour;
class AGhostRatBehaviour;
class ANTCharEntity;

// The ghost rat (0x430 bytes, align 16; TClass parent AEnemy). Its main
// vtable is _vt.9AGhostRat, the ATriggerUtil base's is _vt.9AGhostRat.12ATriggerUtil and its
// TObject vtable is _vt.9AGhostRat.7TObject. An ANTEntityComponent owner pointer points
// at the AEnemy part (+0x10); the ghost it chases is kept at +0x400 (the
// schedule reads that object's translation, AGhostRat::CanSteal too). The code is in
// src/game/AGhostRat.cpp.
class AGhostRat : public AEnemy {
public:

    TDECLARE_CLASS();

public:
    AGhostRat();
    virtual ~AGhostRat(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnDeath(); // slot 46
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void SetPhasedOut(TINT a_iPhasedOut); // slot 142
    virtual TINT GetEnemyType(); // slot 145
    virtual void Reset(TINT a_iOpaque); // slot 147

    // Non-virtual helpers, all before the static initialiser.
    TBOOL CanSteal();
    void Disappear();
    void StartChase();

    ANTCharEntity *m_pChased; // 0x400: the character being chased
    TUINT8 m_aUnk404[0x1C];   // 0x404..0x41F
    TFLOAT m_fChaseTime;         // 0x420: chase timer
    TUINT8 m_aUnk424[0xC];    // 0x424..0x42F
};

#endif
