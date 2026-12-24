#ifndef GAME_AGHOSTRAT_H
#define GAME_AGHOSTRAT_H

#include "game/AEnemy.h"
#include "toshi/TVector3.h"

class AGhostRatBehaviour;
class ANTCharEntity;

// The ghost rat (0x430 bytes, align 16; TClass parent AEnemy). Its main
// vtable is lbl_8006B850, the ATriggerUtil base's is lbl_8006B830 and its
// TObject vtable is lbl_8006BDF0. An ANTEntityComponent owner pointer points
// at the AEnemy part (+0x10); the ghost it chases is kept at +0x400 (the
// schedule reads that object's translation, fn_7F0F7E94 too). The code is in
// src/game/AGhostRat.cpp.
class AGhostRat : public AEnemy {
public:

    TDECLARE_CLASS();

public:
    AGhostRat();
    virtual ~AGhostRat(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F084690(); // slot 46
    virtual void PlayStateAnimation(TINT a_iUnk); // slot 133
    virtual AGhostRatBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void Unk7F07F5BC(TINT a_iUnk); // slot 142
    virtual TINT Unk145(); // slot 145
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147

    // Non-virtual helpers, all before the static initialiser.
    TBOOL Unk7F0F7E94();
    void Unk7F0F7F00();
    void Unk7F0F7FA0();

    ANTCharEntity *m_pUnk400; // 0x400: the character being chased
    TUINT8 m_aUnk404[0x1C];   // 0x404..0x41F
    TFLOAT m_fUnk420;         // 0x420: chase timer
    TUINT8 m_aUnk424[0xC];    // 0x424..0x42F
};

#endif
