#ifndef GAME_ADOOMSDAYTROOPER_H
#define GAME_ADOOMSDAYTROOPER_H
class AAnimationBreakpoint;

#include "game/AEnemy.h"

class AAnimationBreakpointFrame;

// ADoomsdayTrooper (0x610 bytes). Its main vtable is lbl_800613A0, stored at
// 0x24 by fn_7F0CE008. tools/vtdiff.py against AEnemy (lbl_8005C838) lists
// the overrides below; AEnemy is the closest shared class (31 changed slots
// plus the new slot 179, against many more for ANTCharEntity).
class ADoomsdayTrooper : public AEnemy {
    TDECLARE_CLASS();

public:
    ADoomsdayTrooper(TINT a_iUnk) __asm__("fn_7F0CE008");
    virtual ~ADoomsdayTrooper(); // slot 1: fn_7F0CE578

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F0CE9B0"); // slot 11
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount) __asm__("fn_7F0D0A9C"); // slot 20
    virtual void Unk7F083C50() __asm__("fn_7F0CEC58"); // slot 22
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F0CECA4"); // slot 25
    virtual TFLOAT Unk7F084634() __asm__("fn_7F0D17D8"); // slot 27
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F0CEDDC"); // slot 33
    virtual void Unk7F084690() __asm__("fn_7F0CF688"); // slot 46
    virtual TINT Unk7F08470C() __asm__("fn_7F0D1098"); // slot 56
    virtual void Unk7F084714(TINT a_iUnk) __asm__("fn_7F0D1050"); // slot 58
    virtual void Unk7F084718() __asm__("fn_7F0D1174"); // slot 59
    virtual void Unk7F086BE8() __asm__("fn_7F0D0C7C"); // slot 77
    virtual TFLOAT Unk7F07FAB0() __asm__("fn_7F0D17E4"); // slot 87
    virtual void Unk7F07E24C() __asm__("fn_7F0CF108"); // slot 99
    virtual void Unk7F080464() __asm__("fn_7F0D1760"); // slot 104
    virtual void Unk7F08046C() __asm__("fn_7F0D1798"); // slot 105
    virtual void Unk7F08048C() __asm__("fn_7F0D03E4"); // slot 113
    virtual TFLOAT Unk7F080490(TINT a_iUnk) __asm__("fn_7F0D0450"); // slot 114
    virtual TFLOAT Unk7F080494() __asm__("fn_7F0D1754"); // slot 115
    virtual void Unk7F07C2F0(TINT a_iUnk) __asm__("fn_7F0CF8C4"); // slot 133
    virtual void *Unk7F079730() __asm__("fn_7F0CE6DC"); // slot 134
    virtual void Unk7F0797A4() __asm__("fn_7F0CE754"); // slot 136
    virtual void Unk7F080534(class AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk) __asm__("fn_7F0CFDD4"); // slot 138
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry) __asm__("fn_7F0CFF94"); // slot 140
    virtual TINT Unk145() __asm__("fn_7F0D174C"); // slot 145 (pure in AEnemy)
    virtual void Unk7F0BCCC0() __asm__("fn_7F0CE7C8"); // slot 147
    virtual void Unk7F0C0818() __asm__("fn_7F0D035C"); // slot 149
    virtual TBOOL Unk7F0BDF80() __asm__("fn_7F0D0DB0"); // slot 154
    virtual void Unk7F0C0834() __asm__("fn_7F0CEF6C"); // slot 155
    virtual void Unk7F0BE470() __asm__("fn_7F0CF7D8"); // slot 166
    virtual void Unk7F0BF248() __asm__("fn_7F0CEC28"); // slot 167
    virtual void Unk7F0BECEC() __asm__("fn_7F0D11BC"); // slot 170
    virtual void Unk7F0C0908(ANTWorldEntity *a_pEntity, void *a_pUnk) __asm__("fn_7F0D0EE8"); // slot 174
    virtual TINT Unk7F0D17D0() __asm__("fn_7F0D17D0"); // slot 179 (new): fn_7F0D17D0 returns 0 in r3

    // ADoomsdayTrooperSchedule reads the current-task value here.
    void Unk7F0D0260(TINT a_iUnk) __asm__("fn_7F0D0260");
    TBOOL Unk7F0D0ADC() __asm__("fn_7F0D0ADC");
    TINT Unk7F0D0C68() __asm__("fn_7F0D0C68");
    TINT Unk7F0D0C60() __asm__("fn_7F0D0C60");

    TUINT8 m_aUnk400[0x43C - 0x400]; // 0x400..0x43B
    TFLOAT m_fUnk43C;               // 0x43C: the behaviour's timed stun value
    TINT m_iUnk440;                 // 0x440: its counter (owner pointer +0x430)
    TUINT8 m_aUnk444[0x610 - 0x444]; // 0x444..0x60F

};

#endif
