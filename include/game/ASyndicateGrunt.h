#ifndef GAME_ASYNDICATEGRUNT_H
#define GAME_ASYNDICATEGRUNT_H
class AAnimationBreakpoint;

#include "game/AEnemy.h"

class AAnimationBreakpointFrame;

// ASyndicateGrunt (0x430 bytes) is registered in game/Unk7F0C877C.cpp. Its
// main vtable is lbl_8005E500, whose only differences from AEnemy's
// lbl_8005C838 are the overrides below (tools/vtdiff.py). Its constructor is
// fn_7F0C90A4 and its destructor fn_7F0C9508.
class ASyndicateGrunt : public AEnemy {
public:
    static TClass ms_oClass;

    ASyndicateGrunt(TINT a_iUnk0, TINT a_iUnk4) __asm__("fn_7F0C90A4");
    virtual ~ASyndicateGrunt(); // slot 1: fn_7F0C9508

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F0C9690"); // slot 11
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F0CA910"); // slot 25
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F0C9B34"); // slot 33
    virtual void Unk7F084690() __asm__("fn_7F0C9B80"); // slot 46
    virtual void Unk7F07E24C() __asm__("fn_7F0C9BDC"); // slot 99
    virtual void Unk7F07E374() __asm__("fn_7F0CAADC"); // slot 100
    virtual void Unk7F07E49C() __asm__("fn_7F0CA9C8"); // slot 101
    virtual TBOOL Unk7F080464() __asm__("fn_7F0CB060"); // slot 104
    virtual TBOOL Unk7F08046C() __asm__("fn_7F0CB068"); // slot 105
    virtual void Unk7F08048C() __asm__("fn_7F0CABF0"); // slot 113
    virtual TFLOAT Unk7F080490(TINT a_iUnk) __asm__("fn_7F0CAC44"); // slot 114
    virtual TFLOAT Unk7F080494() __asm__("fn_7F0CB054"); // slot 115
    virtual void Unk7F0804C4() __asm__("fn_7F0C9DD0"); // slot 121
    virtual void Unk7F07C2F0(TINT a_iUnk) __asm__("fn_7F0C9E94"); // slot 133
    virtual void *Unk7F079730() __asm__("fn_7F0C9578"); // slot 134
    virtual void Unk7F0797A4() __asm__("fn_7F0C95F0"); // slot 136
    virtual void Unk7F080534(class AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk) __asm__("fn_7F0CA270"); // slot 138
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry) __asm__("fn_7F0CA650"); // slot 140
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime) __asm__("fn_7F0CA0F0"); // slot 141
    virtual TINT Unk145() __asm__("fn_7F0CB03C"); // slot 145: returns 0
    virtual void Unk7F0BCCC0() __asm__("fn_7F0C9664"); // slot 147
    virtual TFLOAT Unk7F0CB044() __asm__("fn_7F0CB044"); // slot 179

    // Clears the grunt's active projectile (fn_7F0C9E34).
    void Unk7F0C9E34() __asm__("fn_7F0C9E34");

    TINT m_iUnk400;         // 0x400: the schedule's slot 16/19 reads this word
    TUINT8 m_aUnk404[8];    // 0x404..0x40B
    TINT m_iUnk40C;         // 0x40C: cleared by the schedule for id 0x3A
    TUINT8 m_aUnk410[0x20]; // 0x410..0x42F
};

#endif
