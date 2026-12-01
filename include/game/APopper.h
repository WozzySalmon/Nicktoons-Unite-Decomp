#ifndef GAME_APOPPER_H
#define GAME_APOPPER_H

#include "game/AEnemy.h"

class AShieldPopper;
class TPString8;
class TVector4;

// APopper (0x420 bytes), parent AEnemy. Its main vtable is lbl_8006E750,
// its TObject vtable lbl_8006ECF0 and its TUnk7F13ED24 table lbl_8006E730.
// The code is in src/game/APopper.cpp.
class APopper : public AEnemy {
    TDECLARE_CLASS();

public:
    APopper();
    virtual ~APopper(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount); // slot 20
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F084690(); // slot 46
    virtual TINT Unk7F08470C(); // slot 56
    virtual void Unk7F07DD00(TINT a_iUnk, const TVector4 *a_pUnk); // slot 98
    virtual void Unk7F07F1A4(); // slot 103
    virtual TINT Unk7F080484(); // slot 111
    virtual void Unk7F08048C(); // slot 113
    virtual TFLOAT Unk7F080490(TINT a_iUnk); // slot 114
    virtual TFLOAT Unk7F080494(); // slot 115
    virtual void Unk7F07C2F0(TINT a_iUnk);
    virtual void *Unk7F079730(); // slot 134
    virtual void Unk7F0797A4(); // slot 136
    virtual void Unk7F080534(class AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT Unk145(); // slot 145
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147
    virtual void Unk7F0BEBC0(); // slot 159

    TFLOAT m_fUnk400;         // 0x400: facing angle
    TFLOAT m_fUnk404;         // 0x404: time until the next shot
    TINT m_aUnk408[4];        // 0x408: the four gun bones
    TINT m_iUnk418;           // 0x418: the centre gun bone
    AShieldPopper *m_pUnk41C; // 0x41C

    void Unk7F0BDF20(TINT a_iUnk) __asm__("fn_7F0BDF20");

private:
    void Unk7F103634();
    void Unk7F103D30();
};

#endif
