#ifndef GAME_ADOOMSDAYTROOPER_H
#define GAME_ADOOMSDAYTROOPER_H
class AAnimationBreakpoint;

#include "game/AEnemy.h"
#include "game/AShieldDoomsday.h"
#include "game/TUnk7F1E34B0.h"
#include "toshi/TRef.h"

class AAnimationBreakpoint;
class TPString8;
class TVector4;

// ADoomsdayTrooper (0x610 bytes, align 16; TClass parent AEnemy). Its main
// vtable is lbl_800613A0 (stored at 0x24 by its constructor), its TObject
// vtable lbl_80061948 (0x28) and its TUnk7F13ED24 vtable lbl_80061380
// (0x2F4). vtdecl against AEnemy names the overrides below. The code is in
// src/game/ADoomsdayTrooper.cpp.
class ADoomsdayTrooper : public AEnemy {
public:

    TDECLARE_CLASS();

public:
    ADoomsdayTrooper(TINT a_iUnk = 0);
    virtual ~ADoomsdayTrooper(); // slot 1: fn_7F0CE578

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount); // slot 20
    virtual void Unk7F083C50(); // slot 22
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual TFLOAT Unk7F084634(); // slot 27
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F084690(); // slot 46
    virtual TINT Unk7F08470C(); // slot 56
    virtual void Unk7F084714(TINT a_iUnk); // slot 58
    virtual void Unk7F084718(); // slot 59
    virtual void Unk7F086BE8(TVector4 &a_rOut); // slot 77
    virtual TFLOAT Unk7F07FAB0(); // slot 87
    virtual void Unk7F07E24C(); // slot 99
    virtual TBOOL Unk7F080464(); // slot 104
    virtual TBOOL Unk7F08046C(); // slot 105
    virtual void Unk7F08048C(); // slot 113
    virtual void Unk7F080490(TINT a_iUnk); // slot 114
    virtual TFLOAT Unk7F080494(); // slot 115
    virtual void Unk7F07C2F0(TINT a_iUnk); // slot 133
    virtual void *Unk7F079730(); // slot 134
    virtual void Unk7F0797A4(); // slot 136
    virtual void Unk7F080534(class AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140
    virtual TINT Unk145(); // slot 145 (pure in AEnemy)
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147
    virtual void Unk7F0C0818(); // slot 149
    virtual TBOOL Unk7F0BDF80(TINT a_iKind); // slot 154
    virtual void Unk7F0C0834(ANTWorldEntity *a_pEntity, TINT a_iUnk); // slot 155
    virtual void Unk7F0BE470(); // slot 166
    virtual void Unk7F0BF248(); // slot 167
    virtual void Unk7F0BECEC(); // slot 170
    virtual void Unk7F0C0908(ANTWorldEntity *a_pEntity, TINT a_iUnk); // slot 174
    virtual TINT Unk7F0D17D0(); // slot 179 (new): fn_7F0D17D0 returns 0 in r3

    // Stand-ins for inline members removed by the original linker; their
    // strings and constant stay in this unit's .rodata.
    static TSTRIPPED const TCHAR *UnkStrippedBH();
    static TSTRIPPED const TCHAR *UnkStrippedEmpty();
    static TSTRIPPED TFLOAT UnkStrippedMinusOne();

    // Non-virtual helpers, all emitted before the static initialiser.
    void Unk7F0D0260(TINT a_iUnk);
    TBOOL Unk7F0D0ADC();
    TINT Unk7F0D0C68();
    TINT Unk7F0D0C60();
    
    void Unk7F0CF304(TINT a_iUnk);
    void Unk7F0CF434();
    void Unk7F0CF504();
    void Unk7F0D0548();
    void Unk7F0D054C();
    void Unk7F0D0550();
    void Unk7F0D0744(TFLOAT a_fDeltaTime);
    void Unk7F0D09E0();
    void Unk7F0D0A9C();
    void Unk7F0D0AF4(TFLOAT a_fDeltaTime);
    TINT Unk7F0D0E44();
    void Unk7F0D10E0(TINT a_iUnk);

    TUnk7F1E34B0 m_oUnk400;     // 0x400..0x417: the dash effect
    TINT m_iUnk418;             // 0x418
    TINT m_iUnk41C;             // 0x41C: 1 between ImpactStart and ImpactEnd
    TINT m_iUnk420;             // 0x420
    void *m_pUnk424;            // 0x424: the missile effect (AParticleSystemGeneric)
    TRef<AModelInstance> m_pModel428; // 0x428
    TFLOAT m_fUnk42C;           // 0x42C
    TINT m_iUnk430;             // 0x430: "ch_weapon_tip_locator" bone
    TINT m_iUnk434;             // 0x434: "ch_weapon_butt_locator" bone
    TINT m_iUnk438;             // 0x438: "c_r_forearm" bone
    // 0x43C: the behaviour's timed stun value and its counter (owner
    // pointer +0x430). The original clears both through the pair's address
    // (`addi rN,this,0x43C; ...; stw 0,4(rN)`), as an inline on the pair.
    struct TUnk43C {
        // Reset is defined first: GCC 2.95 does not inline a member into an
        // inline defined before it in the class.
        void Reset()
        {
            m_fTime = 0.0f;
            m_iCount = 0;
        }
        TUnk43C() { Reset(); }
        // Counts a running time down; true once it drops below 0.
        TBOOL Tick(TFLOAT a_fDeltaTime)
        {
            if (!(m_fTime <= 0.0f)) {
                m_fTime -= a_fDeltaTime;
                return m_fTime < 0.0f;
            }
            return TFALSE;
        }
        TFLOAT m_fTime;         // 0x43C
        TINT m_iCount;          // 0x440
    } m_oUnk43C;
    TFLOAT m_fUnk444;           // 0x444
    TFLOAT m_fUnk448;           // 0x448
    TFLOAT m_fUnk44C;           // 0x44C
    TINT m_iUnk450;             // 0x450
    TUINT8 m_aUnk454[0xC];      // 0x454..0x45F
    AShieldDoomsday m_oShield;  // 0x460..0x5DF
    TUINT8 m_aUnk5E0[0x10];     // 0x5E0..0x5EF
    TFLOAT m_fUnk5F0;           // 0x5F0: the recoil distance
    TINT m_iUnk5F4;             // 0x5F4
    TINT m_iUnk5F8;             // 0x5F8
    TINT m_iUnk5FC;             // 0x5FC: "c_spine" bone
    TINT m_iUnk600;             // 0x600
    TUINT8 m_aUnk604[0xC];      // 0x604..0x60F
};

#endif
