#ifndef GAME_AJACKFENTON_H
#define GAME_AJACKFENTON_H

#include "game/AEnemy.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F1F6E64.h"
#include "toshi/TRef.h"

class AAIBehaviour;
class AAnimationBreakpoint;
class AAIPathFinder;
class TPString8;
class TVector4;

// Jack Fenton (0x450 bytes), an enemy with two glove models whose bones are
// driven by two animated values. Its main vtable is lbl_8006C458 (AEnemy's
// 178 slots with the overrides below), its ATriggerUtil table lbl_8006C438
// and its TObject table lbl_8006C9F8. The code is in src/game/AJackFenton.cpp.
class AJackFenton : public AEnemy {
    TDECLARE_CLASS();

public:
    AJackFenton();
    virtual ~AJackFenton(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetVisible(TINT a_iUnk); // slot 18
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pUnk, TINT a_iState, TVector4 *a_pOut); // slot 33
    virtual TINT Unk7F084664(); // slot 40
    virtual void Unk7F084690(); // slot 46
    virtual TBOOL IsPlayerControlled(); // slot 81
    virtual TINT Unk7F0803D4(); // slot 94
    virtual void Unk7F07E24C(); // slot 99
    virtual TBOOL Unk7F080464(); // slot 104
    virtual TBOOL Unk7F08046C(); // slot 105
    virtual void Unk7F08048C(); // slot 113
    virtual void Unk7F080490(TINT a_iUnk); // slot 114
    virtual TFLOAT Unk7F080494(); // slot 115
    virtual void PlayStateAnimation(TINT a_iUnk); // slot 133
    virtual void *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT Unk145(); // slot 145
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147
    virtual void Unk7F0BFB04(TINT a_iUnk); // slot 156
    virtual TINT Unk7F0C0840(); // slot 158
    virtual void Unk7F0BEBC0(const TVector4 &a_rcFrom); // slot 159

    TINT m_iUnk400; // 0x400: the glove state
    TRef<AModelInstance> m_aGloves[2]; // 0x404: the left and right gloves
    TFLOAT m_afGloveTimes[2]; // 0x40C: how long each glove has been out (see Tick)
    TINT m_iUnk414; // 0x414: the left glove's hand bone
    TINT m_iUnk418; // 0x418: the right glove's hand bone
    TUnk7F1F6E64 m_oUnk41C; // 0x41C
    TUnk7F1F6E64 m_oUnk430; // 0x430
    TUINT8 m_aUnk444[0xC]; // 0x444..0x44F
};

#endif
