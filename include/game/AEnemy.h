#ifndef GAME_AENEMY_H
#define GAME_AENEMY_H
class AAnimationBreakpoint;

#include "game/ANTCharEntity.h"
#include "game/TUnk7F13ED24.h"
#include "toshi/TDList.h"
#include "toshi/TBitField.h"
#include "game/TUnk7F0958F0.h"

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

// The base of the enemies (0x400 bytes). Its code is in
// src/game/AEnemy.cpp. The ANTCharEntity part is at 0x10 (vtable pointer at
// 0x24, TObject at 0x28) and TUnk7F13ED24 at 0x2F0. The first slots below
// are the ones whose function differs from ANTCharEntity's, then its new
// slots, 145-178. Slot 34's override is also TUnk7F13ED24's slot 2 (its
// table for that base is lbl_8005C818).
class AEnemy : public TStubBaseNode10, public ANTCharEntity, public TUnk7F13ED24 {
    TDECLARE_CLASS();

public:
    AEnemy(const TPString8 &a_rName);
    virtual ~AEnemy(); // slot 1

    // Components of an enemy call these on the AEnemy at 0x10 before the
    // ANTEntityComponent at 0x20 (fn_7F0DD9E4 / fn_7F0DDEF0).
    void Unk7F0DD9E4(TINT a_iUnk);
    void Unk7F0DDEF0(TINT a_iUnk);

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual TBOOL Unk7F084608(); // slot 15
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount); // slot 20
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime); // slot 25
    // Slot 33: a hit. a_pUnk is the attacker (its position at 0x48 is the
    // knock-back origin), a_iUnk the kind of attack and a_pOut its position.
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F0BD818"); // slot 33
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties); // slot 34
    virtual TINT Unk7F084664(); // slot 40
    virtual void Unk7F084690() __asm__("fn_7F0BE2BC"); // slot 46
    virtual TBOOL Unk7F0846BC(); // slot 52
    virtual TINT Unk7F08470C(); // slot 56: the original returns 0 or 1
    virtual void Unk7F084714(TINT a_iUnk); // slot 58
    virtual void Unk7F084718(); // slot 59
    virtual TBOOL Unk7F080388(); // slot 81
    virtual void Unk7F07DD00(TINT a_iUnk, const TVector4 *a_pUnk); // slot 98
    virtual void Unk7F07E24C(); // slot 99
    virtual void Unk7F07E374(const TVector4 &a_rcDirection); // slot 100
    virtual void Unk7F07E49C(const TVector4 &a_rcDirection); // slot 101
    virtual void Unk7F07E5C4(TINT a_iState, const TVector4 &a_rcTarget); // slot 102
    virtual TBOOL Unk7F080464(); // slot 104
    virtual TBOOL Unk7F08046C(); // slot 105
    virtual TINT Unk7F080484(); // slot 111
    virtual void Unk7F07FC00(TINT a_iUnk, TObject *a_pOther); // slot 112: AGhost reads r4 and passes both on
    virtual void *Unk7F0804D0(); // slot 123
    virtual TVector4 Unk7F080504(); // slot 128
    virtual void Unk7F07C2F0(TINT a_iUnk = 0); // slot 133
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140

    // Plays a reachable animation on the object at 0xE0 (fn_7F0BFAB4).
    TBOOL Unk7F0BFAB4(const TPString8 &a_rName);
    // Plays sound a_iSound (and the hit sound) at the enemy.
    void Unk7F0BDF20(TINT a_iSound);
    void Unk7F0BE428();
    // Asks the object at 0x3F4 (fn_7F0C4FDC) for a flag.
    TBOOL Unk7F0BE44C();
    TBOOL Unk7F0BFD58(TVector4 *a_pOut);

    virtual TINT Unk145() = 0; // slot 145: pure (ASyndicateGrunt returns 0, its grunts 1/2/5)
    virtual void Unk7F0C07D8(); // slot 146
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147
    virtual TBOOL Unk7F0C0800(); // slot 148: the phase soldier tests it
    virtual void Unk7F0C0818(); // slot 149
    virtual void Unk7F0BE1E4(TINT a_iUnk, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition); // slot 150
    virtual void Unk7F0BFDC4(); // slot 151
    virtual void Unk7F0BE57C(TFLOAT a_fUnk1, TFLOAT a_fUnk2); // slot 152
    virtual TBOOL Unk7F0BFE78(ANTCharEntity *a_pTarget); // slot 153
    virtual TBOOL Unk7F0BDF80(TINT a_iKind); // slot 154
    virtual void Unk7F0C0834(ANTWorldEntity *a_pEntity, TINT a_iUnk); // slot 155: AGhost reads an entity in r4; APlayerEntity slot 153 passes itself and its weapon state (0x174)
    virtual void Unk7F0BFB04(TINT a_iUnk); // slot 156
    // Slots 40, 52, 81, 104, 105, 111, 123, 128, 146, 148, 149, 155, 158,
    // 161-164, 174 and 175 are inline: src/game/AEnemy.cpp defines them in
    // the original's order.
    // Slot 157 takes four values in r4-r7 (r5, r6 and r7 are read; AShieldPopper passes the
    // arguments of its slot 33 and a 0): the original returns 0 or 1.
    virtual TINT Unk7F0BE9C8(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4); // slot 157
    virtual TINT Unk7F0C0840(); // slot 158: the schedules test its result
    virtual void Unk7F0BEBC0(const TVector4 &a_rcFrom); // slot 159
    virtual void Unk7F0BFCB8(class TUnk7F129738 *a_pUnk); // slot 160
    virtual TBOOL Unk7F0C0848(); // slot 161
    virtual void Unk7F0C0860(TBOOL a_bOn); // slot 162
    virtual TBOOL Unk7F0C088C(); // slot 163
    virtual void Unk7F0C08A4(TBOOL a_bOn); // slot 164
    virtual void Unk7F0BFD10(); // slot 165
    virtual void Unk7F0BE470(); // slot 166
    virtual void Unk7F0BF248(); // slot 167
    virtual void Unk7F0BF42C(); // slot 168
    virtual TBOOL Unk7F0BE018(TINT a_iUnk); // slot 169: returns a flag; AGhostRat passes r4
    virtual void Unk7F0BECEC(); // slot 170
    virtual void Unk7F0BEED0(); // slot 171
    // fn_7F0BE268 tests r4; AGhostPirate's fn_7F0DDEF0 passes a flag.
    virtual void Unk7F0BE268(TINT a_iUnk); // slot 172
    // fn_7F0C00D4 reads r4-r7 and f1-f2: every caller passes the facing
    // direction (Unk7F084050's result) in r4 and a copy of a vector in r7.
    // The parameter order is the one that schedules all five callers'
    // argument set-up like the original (ADoomsdayTrooper, APhaseSoldier,
    // AGhost).
    virtual TBOOL Unk7F0C00D4(const TVector4 &a_rDirection, TFLOAT a_fUnk1, TFLOAT a_fUnk2,
                             TINT a_iUnk1, TINT a_iUnk2, TVector4 a_vVector)
        __asm__("fn_7F0C00D4"); // slot 173
    // fn_7F0D8B6C reads r4 and r5; ADoomsdayTrooper compares r5 with 0x40.
    virtual void Unk7F0C0908(ANTWorldEntity *a_pEntity, TINT a_iUnk); // slot 174
    virtual void Unk7F0C091C(TFLOAT a_fUnk); // slot 175
    virtual TINT Unk7F0BD6E0(); // slot 176: AGhost's override returns 0/1
    virtual void Unk7F0BD0C0(); // slot 177
    virtual void Unk7F0BD0A8(); // slot 178

    void Unk7F0BDD88(void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition);
    void Unk7F0BE034(void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition) __asm__("fn_7F0BE034");
    void Unk7F0BE5E0();

    TUINT8 m_aUnk2F8[8];      // 0x2F8..0x2FF
    // 0x300: bit 0 "Persistant" (slot 148), bits 1 and 2 select the stun
    // times of slot 157.
    TBitField<32> m_oUnk300;
    TUINT8 m_aUnk304[0xC];    // 0x304..0x30F
    TUnk7F0958F0 m_oUnk310;   // 0x310
    TUINT8 m_aUnk394[0xC];    // 0x394..0x39F
    TINT m_iUnk3A0;           // 0x3A0: slot 158 returns it
    TFLOAT m_fUnk3A4;         // 0x3A4
    TFLOAT m_fUnk3A8;         // 0x3A8: the stun time (slot 157)
    TFLOAT m_fUnk3AC;         // 0x3AC
    TFLOAT m_fUnk3B0;         // 0x3B0
    class TUnk7F1E5D34 *m_pUnk3B4; // 0x3B4: Jack's hand effect; the grunt's destructor releases it
    class APropBreakable *m_pUnk3B8; // 0x3B8: the toy the enemy carries, from TUnk7F0C8CD0's pool (slots 167/168)
    TINT m_iUnk3BC;           // 0x3BC: the last attack kind; cleared by Unk7F0C70A8
    // 0x3C0: slot 46 (AEnemy's and APlankton's) stores the model's forward
    // axis here, scaled. (ADeathZone and AGiantClamBehaviour reach 0x3C4 from
    // the ANTCharEntity part at 0x10, so that is m_oUnk3D4.)
    TVector4 m_vUnk3C0;
    TINT m_iUnk3D0;           // 0x3D0: Jack checks it in slot 11
    // 0x3D4: bit 3 disables AGiantClamBehaviour's target checks; ADeathZone
    // sets bit 2; AZombieBase sets bit 7 on its ghosts with Set (`lwzx`).
    TBitField<32> m_oUnk3D4;
    TINT m_iUnk3D8;           // 0x3D8: the fewest pickups dropped; cleared by AGhostRat's slot 46
    TINT m_iUnk3DC;           // 0x3DC: the most pickups dropped; cleared by AGhostRat's slot 46
    TUINT m_uiUnk3E0;         // 0x3E0: the kind of pickup dropped (the enemy pool's spawn function sets it)
    class TUnk7F129738 *m_pUnk3E4; // 0x3E4 (slot 160)
    TFLOAT m_fUnk3E8;         // 0x3E8
    TFLOAT m_fUnk3EC;         // 0x3EC
    // The trigger that spawned this enemy (AEnemyTrigger's slot 11).
    AEnemyTrigger *m_pUnk3F0; // 0x3F0
    class TUnk7F0C4D80 *m_pUnk3F4; // 0x3F4: the hit animations
    TFLOAT m_fUnk3F8;         // 0x3F8
    TINT m_iUnk3FC;           // 0x3FC
};

#endif
