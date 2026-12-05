#ifndef GAME_AJIMMY_H
#define GAME_AJIMMY_H

#include "game/APlayerEntity.h"

class AWeaponAirBlaster;
class AWeaponFlareGun;
class AWeaponShrinkGun;
class AWeaponQuarterBackGear;
class AAnimationBreakpoint;
class ASSeq;

// Jimmy's player entity (0x570 bytes), in game/AJimmy.cpp. Its main vtable is
// _vt.6AJimmy (APlayerEntity's with the overrides below) and its TObject
// vtable _vt.6AJimmy.7TObject. The overrides keep the names and argument
// types of the slots in the parent headers (tools/vtdiff.py _vt.6AJimmy
// lbl_80058B28); the ones not written yet keep their addresses' names.
// m_iUnk174 is the weapon in hand: 0 the air blaster, 1 the shrink gun, 2
// the quarter-back gear, 3 the flare gun.
class AJimmy : public APlayerEntity {
    TDECLARE_CLASS();

public:
    AJimmy();
    virtual ~AJimmy(); // slot 1

    virtual TBOOL Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3) __asm__("fn_7F099864"); // slot 6
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F096520"); // slot 11
    virtual void Unk7F08461C(TINT a_iUnk); // slot 18
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount); // slot 20
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F097DE4"); // slot 25
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual TFLOAT Unk7F082CE0(); // slot 36
    virtual void Unk7F084690(); // slot 46
    virtual void Unk7F084708(); // slot 55
    virtual void Unk7F084798(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F097C98"); // slot 68
    virtual TINT Unk7F07EB70(TINT a_iState); // slot 93
    virtual TBOOL Unk7F0803DC(TINT a_iState) __asm__("fn_7F096C24"); // slot 95
    virtual TBOOL Unk7F07EA70(); // slot 106
    virtual TBOOL Unk7F0804A0(); // slot 116
    virtual void Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut) __asm__("fn_7F099C20"); // slot 126
    virtual TFLOAT Unk7F0804F8(); // slot 127
    virtual void Unk7F079A08() __asm__("fn_7F0963C0"); // slot 130
    virtual void Unk7F079990(TFLOAT a_fDeltaTime); // slot 131
    virtual void Unk7F07A364(TFLOAT a_fDeltaTime) __asm__("fn_7F0996A0"); // slot 132
    virtual void Unk7F07C2F0(TINT a_iUnk = 0); // slot 133
    virtual void *Unk7F079730(); // slot 134
    virtual void Unk7F0797A4(); // slot 136
    virtual void Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk) __asm__("fn_7F096EB0"); // slot 138
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry) __asm__("fn_7F097220"); // slot 140
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime); // slot 141
    virtual void Unk7F09C968(TINT a_iUnk = 0) __asm__("fn_7F0994D0"); // slot 149
    virtual TBOOL Unk7F0A3BDC(); // slot 155
    virtual TFLOAT Unk158(); // slot 158
    virtual void Unk7F0A7654(); // slot 159
    virtual TBOOL Unk7F0A56A8(); // slot 160
    virtual void Unk7F0A76E4(TINT a_iUnk) __asm__("fn_7F098940"); // slot 162
    virtual TBOOL Unk7F09C768(TINT a_iUnk); // slot 163
    virtual void Unk7F09D298(TINT a_iUnk) __asm__("fn_7F098C9C"); // slot 165
    virtual void Unk7F0A76E8() __asm__("fn_7F098D84"); // slot 167
    virtual void Unk7F0A76EC(TINT a_iUnk); // slot 168
    virtual void Unk7F0A76F8() __asm__("fn_7F098FD0"); // slot 171
    virtual TINT Unk7F0A76FC(ANTWorldEntity *a_pOther); // slot 172
    virtual TBOOL Unk7F09C7FC(); // slot 175
    virtual void Unk7F0A3240() __asm__("fn_7F099240"); // slot 176
    virtual void Unk7F0A7704(); // slot 188
    virtual TBOOL Unk7F0A7708() __asm__("fn_7F099DDC"); // slot 192
    virtual void Unk7F0A7710(TINT a_iUnk) __asm__("fn_7F099F58"); // slot 193
    virtual const TCHAR *Unk195(); // slot 195
    virtual TINT Unk7F0A771C(); // slot 196
    virtual TINT Unk7F0A7724(TINT a_iUnk); // slot 197
    // Slot 199, Jimmy's own: adds the counter 9 of TUnk80195C40 to itself.
    virtual void Unk7F099D9C(); // slot 199

    void Unk7F099AB4(TINT a_iUnk) __asm__("fn_7F099AB4");
    void Unk7F0967D4() __asm__("fn_7F0967D4");
    void Unk7F098020(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F098020");
    // Stops the air blaster's moves.
    void Unk7F098320();
    void Unk7F0983E8(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F0983E8");
    // Stops the flare gun's moves.
    void Unk7F098690();
    void Unk7F098768(); // the gear's Unk7F1986A4(1)
    // The weapon in hand's animation for the state a_iState.
    void Unk7F098798(TINT a_iState, TFLOAT a_fTime);
    void Unk7F098838();
    // The shrink gun's overload: called by AWeaponShrinkGun (through
    // ANTCharEntity's declaration).
    void Unk7F099414();

    TINT m_iUnk540;                    // 0x540: bone "ch_r_locator"
    TINT m_iUnk544;                    // 0x544: bone "c_head"
    // Jimmy's weapons (the destructor deletes them).
    AWeaponAirBlaster *m_pUnk548;      // 0x548
    AWeaponFlareGun *m_pUnk54C;        // 0x54C
    AWeaponShrinkGun *m_pUnk550;       // 0x550
    AWeaponQuarterBackGear *m_pUnk554; // 0x554
    TINT m_iUnk558;                    // 0x558
    TFLOAT m_fUnk55C;                  // 0x55C
    TINT m_iUnk560;                    // 0x560
    TFLOAT m_fUnk564;                  // 0x564
    TUINT8 m_aUnk568[0x570 - 0x568];   // 0x568..0x56F
};

#endif
