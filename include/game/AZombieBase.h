#ifndef GAME_AZOMBIEBASE_H
#define GAME_AZOMBIEBASE_H
class AAnimationBreakpoint;

#include "game/ANTCharEntity.h"

class AAnimationBreakpointFrame;

// AZombieBase (0x340 bytes), the parent of AZombieFemale. Its main vtable is
// lbl_80092F58; tools/vtdiff.py against ANTCharEntity's lbl_800545E8 gives
// the overrides below and one new slot, 145. Its unit,
// game/Unk7F1A43FC.cpp, is still original code: the constructor takes a
// pooled string (fn_7F1A455C) and the destructor is fn_7F1A4840.
class AZombieBase : public ANTCharEntity {
    TDECLARE_CLASS();

public:
    AZombieBase(const TPString8 &a_rUnk) __asm__("fn_7F1A455C");
    virtual ~AZombieBase();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F1A4C74");      // slot 11
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F1A6034"); // slot 25
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F1A4FF8"); // slot 33
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F1A4A0C");      // slot 34
    virtual void Unk7F084654() __asm__("fn_7F1A4BA4");      // slot 35
    virtual TINT Unk7F084688() __asm__("fn_7F1A66C4");      // slot 45
    virtual TBOOL Unk7F0846BC() __asm__("fn_7F1A669C");     // slot 52
    // The two members used by AZombieSchedule's slot-16 and slot-17
    // overrides. The code is in this class's unit (fn_7F1A5BB0/5FAC).
    TBOOL Unk7F1A5BB0() __asm__("fn_7F1A5BB0");
    void Unk7F1A5FAC(TINT a_iUnk) __asm__("fn_7F1A5FAC");

    virtual TFLOAT Unk7F07FA60() __asm__("fn_7F1A66CC");      // slot 110
    virtual TINT Unk7F080484() __asm__("fn_7F1A6658");      // slot 111
    virtual void Unk7F07C2F0(TINT a_iUnk) __asm__("fn_7F1A60A4");      // slot 133
    virtual void *Unk7F079730() __asm__("fn_7F1A4928");      // slot 134
    virtual void Unk7F0797A4() __asm__("fn_7F1A499C");      // slot 136
    virtual void Unk7F080534(class AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk) __asm__("fn_7F1A627C");      // slot 138
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime) __asm__("fn_7F1A4E1C"); // slot 141
    virtual void Unk7F1A6650() __asm__("fn_7F1A6650");      // slot 145

    // Used by this unit's fn_7F1A5858 and slot 14.
    TBOOL Unk7F1A5858() __asm__("fn_7F1A5858");

    TUINT8 m_aUnk2E0[0x8];  // 0x2E0..0x2E7
    TFLOAT m_fUnk2E8;       // 0x2E8
    TFLOAT m_fUnk2EC;       // 0x2EC: the ghost tests this time
    TINT m_iUnk2F0;         // 0x2F0
    TINT m_iUnk2F4;         // 0x2F4
    TUINT8 m_aUnk2F8[0x30]; // 0x2F8..0x327
    TINT m_iUnk328; // 0x328: the flag fn_7F1A5FAC writes
    TUINT8 m_aUnk32C[0x14]; // 0x32C..0x33F
};

#endif
