#ifndef GAME_AENEMY_H
#define GAME_AENEMY_H
class AAnimationBreakpoint;

#include "game/ANTCharEntity.h"
#include "game/TUnk7F13ED24.h"
#include "toshi/TDList.h"
#include "toshi/TBitField.h"

class TPString8;
class AEnemyTrigger;
class TVector4;

class AAnimationBreakpointFrame;

// AEnemy's first base (0x10 bytes): a list node whose links point at itself,
// then 8 bytes the constructor leaves alone. Its real type is unknown.
class TStubBaseNode10 : public TGenericDList::TNode {
public:
    TUINT8 m_aUnk08[0x8]; // 0x8
};

// The base of the enemies (0x400 bytes). Its unit, game/Unk7F0BC9B8.cpp, is
// not decompiled yet; its constructor is fn_7F0BC9DC and its destructor
// fn_7F0BCB90. The ANTCharEntity part is at 0x10 (vtable pointer at 0x24,
// TObject at 0x28) and TUnk7F13ED24 at 0x2F0. Its main vtable is
// lbl_8005C838: the first slots below are the ones whose function differs
// from ANTCharEntity's (tools/vtdecl.py wrote them), then its new slots,
// 145-178. The types are guesses (void, no arguments) unless a comment
// gives the code that shows them: fix a slot's type here when your code
// calls it. Slot 34's override is also TUnk7F13ED24's slot 2 (its table
// for that base is lbl_8005C818).
class AEnemy : public TStubBaseNode10, public ANTCharEntity, public TUnk7F13ED24 {
    TDECLARE_CLASS();

public:
    void Unk7F0BE428() __asm__("fn_7F0BE428");
    // Asks the object at 0x3F4 (fn_7F0C4FDC) for a flag.
    TBOOL Unk7F0BE44C() __asm__("fn_7F0BE44C");
    TBOOL Unk7F0BFD58(TVector4 *a_pOut) __asm__("fn_7F0BFD58");
    AEnemy(const TPString8 &a_rName) __asm__("fn_7F0BC9DC");
    virtual ~AEnemy(); // slot 1

    // Components of an enemy call these on the AEnemy at 0x10 before the
    // ANTEntityComponent at 0x20 (fn_7F0DD9E4 / fn_7F0DDEF0).
    void Unk7F0DD9E4(TINT a_iUnk);
    void Unk7F0DDEF0(TINT a_iUnk);

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F0BD14C"); // slot 11
    virtual TBOOL Unk7F084608() __asm__("fn_7F0BFE40"); // slot 15
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount) __asm__("fn_7F0BD794"); // slot 20
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F0BFF28"); // slot 25
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F0BD818"); // slot 33
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F0BCC24"); // slot 34
    virtual TINT Unk7F084664() __asm__("fn_7F0C0838"); // slot 40: the original returns 1
    virtual void Unk7F084690() __asm__("fn_7F0BE2BC"); // slot 46
    virtual TBOOL Unk7F0846BC() __asm__("fn_7F0C082C"); // slot 52
    virtual TINT Unk7F08470C() __asm__("fn_7F0BF6CC"); // slot 56: the original returns 0 or 1
    virtual void Unk7F084714(TINT a_iUnk) __asm__("fn_7F0BF770"); // slot 58
    virtual void Unk7F084718() __asm__("fn_7F0BF8DC"); // slot 59
    virtual TBOOL Unk7F080388() __asm__("fn_7F0C0824"); // slot 81
    virtual void Unk7F07DD00(TINT a_iUnk, const TVector4 *a_pUnk) __asm__("fn_7F0C061C"); // slot 98
    virtual void Unk7F07E24C() __asm__("fn_7F0BEF34"); // slot 99
    virtual void Unk7F07E374() __asm__("fn_7F0BF040"); // slot 100
    virtual void Unk7F07E49C() __asm__("fn_7F0BF090"); // slot 101
    virtual void Unk7F07E5C4(TINT a_iState, const TVector4 &a_rcTarget) __asm__("fn_7F0BF0E0"); // slot 102
    virtual TBOOL Unk7F080464() __asm__("fn_7F0C08D0"); // slot 104
    virtual TBOOL Unk7F08046C() __asm__("fn_7F0C08D8"); // slot 105
    virtual TINT Unk7F080484() __asm__("fn_7F0C081C"); // slot 111: the original returns 1
    virtual void Unk7F07FC00(TINT a_iUnk) __asm__("fn_7F0BF60C"); // slot 112: AGhost reads r4 and passes it on
    virtual void *Unk7F0804D0() __asm__("fn_7F0C090C"); // slot 123
    virtual TVector4 Unk7F080504() __asm__("fn_7F0C08E0"); // slot 128
    virtual void Unk7F07C2F0(TINT a_iUnk = 0) __asm__("fn_7F0BF954"); // slot 133
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry) __asm__("fn_7F0BF9E4"); // slot 140

    // Plays a reachable animation on the object at 0xE0 (fn_7F0BFAB4).
    TBOOL Unk7F0BFAB4(const TPString8 &a_rName) __asm__("fn_7F0BFAB4");
    void Unk7F0BDF20(TINT a_iUnk) __asm__("fn_7F0BDF20");

    virtual TINT Unk145() = 0; // slot 145: pure (ASyndicateGrunt returns 0, its grunts 1/2/5)
    virtual void Unk7F0C07D8() __asm__("fn_7F0C07D8"); // slot 146
    virtual void Unk7F0BCCC0(TINT a_iUnk) __asm__("fn_7F0BCCC0"); // slot 147
    virtual TBOOL Unk7F0C0800() __asm__("fn_7F0C0800"); // slot 148: the phase soldier tests it
    virtual void Unk7F0C0818() __asm__("fn_7F0C0818"); // slot 149
    virtual void Unk7F0BE1E4(TINT a_iUnk, void *a_pUnk2, void *a_pUnk3) __asm__("fn_7F0BE1E4"); // slot 150: fn_7F0BE1E4 reads r4 and r6
    virtual void Unk7F0BFDC4() __asm__("fn_7F0BFDC4"); // slot 151
    virtual void Unk7F0BE57C(TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F0BE57C"); // slot 152
    virtual void Unk7F0BFE78() __asm__("fn_7F0BFE78"); // slot 153
    virtual TBOOL Unk7F0BDF80() __asm__("fn_7F0BDF80"); // slot 154
    virtual void Unk7F0C0834(ANTWorldEntity *a_pEntity) __asm__("fn_7F0C0834"); // slot 155: AGhost reads an entity in r4
    virtual void Unk7F0BFB04(TINT a_iUnk) __asm__("fn_7F0BFB04"); // slot 156
    // Slot 157 takes four values in r4-r7 (r5, r6 and r7 are read; AShieldPopper passes the
    // arguments of its slot 33 and a 0): the original returns 0 or 1.
    virtual TINT Unk7F0BE9C8(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_7F0BE9C8"); // slot 157
    virtual TINT Unk7F0C0840() __asm__("fn_7F0C0840"); // slot 158: the schedules test its result
    virtual void Unk7F0BEBC0() __asm__("fn_7F0BEBC0"); // slot 159
    virtual void Unk7F0BFCB8() __asm__("fn_7F0BFCB8"); // slot 160
    virtual TINT Unk7F0C0848() __asm__("fn_7F0C0848"); // slot 161: the original returns 0 or 1
    virtual void Unk7F0C0860() __asm__("fn_7F0C0860"); // slot 162
    virtual TINT Unk7F0C088C() __asm__("fn_7F0C088C"); // slot 163: the original returns 0 or 1
    virtual void Unk7F0C08A4() __asm__("fn_7F0C08A4"); // slot 164
    virtual void Unk7F0BFD10() __asm__("fn_7F0BFD10"); // slot 165
    virtual void Unk7F0BE470() __asm__("fn_7F0BE470"); // slot 166
    virtual void Unk7F0BF248() __asm__("fn_7F0BF248"); // slot 167
    virtual void Unk7F0BF42C() __asm__("fn_7F0BF42C"); // slot 168
    virtual TBOOL Unk7F0BE018(TINT a_iUnk) __asm__("fn_7F0BE018"); // slot 169: returns a flag; AGhostRat passes r4
    virtual void Unk7F0BECEC() __asm__("fn_7F0BECEC"); // slot 170
    virtual void Unk7F0BEED0() __asm__("fn_7F0BEED0"); // slot 171
    // fn_7F0BE268 tests r4; AGhostPirate's fn_7F0DDEF0 passes a flag.
    virtual void Unk7F0BE268(TINT a_iUnk) __asm__("fn_7F0BE268"); // slot 172
    // fn_7F0C00D4 reads r4-r7 and f1-f2: every caller passes the facing
    // direction (Unk7F084050's result) in r4 and a copy of a vector in r7.
    // The parameter order is the one that schedules all five callers'
    // argument set-up like the original (ADoomsdayTrooper, APhaseSoldier,
    // AGhost).
    virtual TBOOL Unk7F0C00D4(const TVector4 &a_rDirection, TFLOAT a_fUnk1, TFLOAT a_fUnk2,
                             TINT a_iUnk1, TINT a_iUnk2, TVector4 a_vVector)
        __asm__("fn_7F0C00D4"); // slot 173
    // fn_7F0D8B6C reads r4 and r5; ADoomsdayTrooper compares r5 with 0x40.
    virtual void Unk7F0C0908(ANTWorldEntity *a_pEntity, TINT a_iUnk)
        __asm__("fn_7F0C0908"); // slot 174
    virtual void Unk7F0C091C() __asm__("fn_7F0C091C"); // slot 175
    virtual TINT Unk7F0BD6E0() __asm__("fn_7F0BD6E0"); // slot 176: AGhost's override returns 0/1
    virtual void Unk7F0BD0C0() __asm__("fn_7F0BD0C0"); // slot 177
    virtual void Unk7F0BD0A8() __asm__("fn_7F0BD0A8"); // slot 178

    TUINT8 m_aUnk2F8[8];              // 0x2F8..0x2FF
    TINT m_iUnk300;                  // 0x300
    TUINT8 m_aUnk304[0x9C];          // 0x304..0x39F
    TINT m_iUnk3A0;                  // 0x3A0
    TFLOAT m_fUnk3A4;                // 0x3A4
    TUINT8 m_aUnk3A8[0xC];           // 0x3A8..0x3B3
    class TUnk7F1E5D34 *m_pUnk3B4;  // 0x3B4: Jack's hand effect; the grunt's destructor releases it
    void *m_pUnk3B8;                 // 0x3B8
    TINT m_iUnk3BC;                 // 0x3BC: cleared by Unk7F0C70A8
    // 0x3C0: slot 46 (AEnemy's and APlankton's) stores the model's forward
    // axis here, scaled. (ADeathZone and AGiantClamBehaviour reach 0x3C4 from
    // the ANTCharEntity part at 0x10, so that is m_oUnk3D4.)
    TVector4 m_vUnk3C0;
    TINT m_iUnk3D0;                // 0x3D0: Jack checks it in slot 11
    // 0x3D4: bit 3 disables AGiantClamBehaviour's target checks; ADeathZone
    // sets bit 2; AZombieBase sets bit 7 on its ghosts with Set (`lwzx`).
    TBitField<32> m_oUnk3D4;
    TINT m_iUnk3D8;          // 0x3D8: cleared by AGhostRat's slot 46
    TINT m_iUnk3DC;          // 0x3DC: cleared by AGhostRat's slot 46
    TINT m_iUnk3E0;         // 0x3E0: the third value the enemy pool's spawn function sets
    TUINT8 m_aUnk3E4[0xC]; // 0x3E4..0x3EF
    // The trigger that spawned this enemy (AEnemyTrigger's slot 11).
    AEnemyTrigger *m_pUnk3F0; // 0x3F0: the trigger that spawned this enemy
    TUINT8 m_aUnk3F4[0xC]; // 0x3F4..0x3FF
};

#endif
