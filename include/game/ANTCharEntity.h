#ifndef GAME_ANTCHARENTITY_H
#define GAME_ANTCHARENTITY_H
class AAnimationBreakpoint;

#include "game/ANTWorldEntityAnimated.h"

class TPString8;
class TUnk7F0BF9E4;
class TVector4;
class TUnk7F069E78;
class TUnkRecordArray;
struct TUnkTrailState;
class TUnkTrailNode;

// A character entity (0x2E0 bytes): the player entities, the enemies and
// the other characters derive from it. Its unit, game/ANTCharEntity.cpp, is
// partly decompiled; its constructor is fn_7F078DE0 and its destructor
// _._13ANTCharEntity (0x7F079338). Its main vtable is _vt.13ANTCharEntity: the first slots below are
// the ones whose function differs from ANTWorldEntityAnimated's (slot
// numbers as in ANTWorldEntity.h; tools/vtdiff.py lists them), then its new
// slots, 81-144, each under the name of its function. The types are guesses
// (void, no arguments) unless a comment gives the code that shows them: fix
// a slot's type here when your code calls it.
class ANTCharEntity : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    // The one a run-time created class's inline default constructor calls
    // (AZombieBase::CreateTObject).
    TSTRIPPED ANTCharEntity();
    ANTCharEntity(const TPString8 &a_rName) __asm__("fn_7F078DE0");
    // Ignores its receiver and reads a float from lbl_80195B1C's object.
    TFLOAT Unk7F1074C4() const __asm__("fn_7F1074C4");
    // fn_7F080240 copies this character's vector at 0x2D0 into slot 14 and
    // clears the motor's vector; the death zones call it on entry and exit.
    void Unk7F080240() __asm__("fn_7F080240");
    virtual ~ANTCharEntity(); // slot 1

    virtual TBOOL Unk5(TINT a_iType, void *a_pInstruction); // slot 5
    virtual TBOOL Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3) __asm__("fn_7F07CFD4"); // slot 6
    virtual TBOOL Unk7(TINT a_iMode, void *a_pInstance, TFLOAT a_fUnk) __asm__("fn_7F07D84C"); // slot 7
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F079B10"); // slot 11
    virtual void Unk7F082814(TBOOL a_bOn) __asm__("fn_7F07F7B4"); // slot 19
    virtual void Unk7F083C50() __asm__("fn_7F07A344"); // slot 22
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F07AF30"); // slot 25
    virtual TVector4 Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor) __asm__("fn_7F07DA60"); // slot 31
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F07B414"); // slot 33
    virtual TINT Unk7F08466C() __asm__("fn_7F0803E8"); // slot 41: the original returns a testable int
    virtual TINT Unk7F084674() __asm__("fn_7F080404"); // slot 42: AProjectileFlare tests the result
    // fn_7F080540 returns 1 (AProjectileVlad tests the slot result).
    virtual TBOOL Unk7F084680() __asm__("fn_7F080540"); // slot 44
    virtual TINT Unk7F084688() __asm__("fn_7F080390"); // slot 45
    // fn_7F10AAC8 compares this slot's float result with the task's time.
    virtual TINT Unk7F0846AC() __asm__("fn_7F08052C"); // slot 50
    virtual void Unk7F084724(TVector4 &a_rOut) __asm__("fn_7F07F8D8"); // slot 61
    virtual void Unk7F082B04(const TVector4 &a_rcColour) __asm__("fn_7F07AEAC"); // slot 66
    virtual void Unk7F084794() __asm__("fn_7F07C818"); // slot 67
    virtual void Unk7F084798(TINT, TINT, TINT) __asm__("fn_7F08053C"); // slot 68

    virtual TBOOL Unk7F080388() __asm__("fn_7F080388"); // slot 81: AGameState tests it before adding a controller
    virtual TINT Unk7F0803B0() __asm__("fn_7F0803B0"); // slot 82
    virtual TBOOL Unk7F07DB44(TINT a_iUnk) __asm__("fn_7F07DB44"); // slot 83
    virtual TBOOL Unk7F07DB8C() __asm__("fn_7F07DB8C"); // slot 84
    virtual void *Unk7F0803B8() __asm__("fn_7F0803B8"); // slot 85: AWeapon reads the result; AProjectileWaterBomb only hits a character whose result is null
    virtual TFLOAT Unk7F07FAA4() __asm__("fn_7F07FAA4"); // slot 86: the original returns f1 (60.0f here)
    virtual TFLOAT Unk7F07FAB0() __asm__("fn_7F07FAB0"); // slot 87: the original returns f1
    virtual TBOOL Unk7F07FABC() __asm__("fn_7F07FABC"); // slot 88
    // fn_7F07EB78 reads the two vectors in r4/r5 and returns a 0/1 result
    // (AAIPathFinder's extra jump precondition).
    virtual TBOOL Unk7F07EB78(const TVector4 &a_rcStart, const TVector4 &a_rcGoal) __asm__("fn_7F07EB78"); // slot 89
    virtual TBOOL Unk7F07EBF0(ANTWorldEntity *a_pOther) __asm__("fn_7F07EBF0"); // slot 90: AAIMoveProbe passes the entity of a collision object
    virtual TFLOAT Unk7F0803C0() __asm__("fn_7F0803C0"); // slot 91: returns 1.5f
    virtual TINT Unk7F0803CC() __asm__("fn_7F0803CC"); // slot 92: fn_7F0803CC returns the word at 0x164
    virtual TINT Unk7F07EB70(TINT) __asm__("fn_7F07EB70"); // slot 93: returns -1; ABob's maps 0x85/0x86 to 0x2B
    // AWeaponPhaseShift passes 0 in r4 to slot 94 (fn_7F196EB4).
    virtual TINT Unk7F0803D4() __asm__("fn_7F0803D4"); // slot 94: no caller sets r4
    // fn_7F0803DC stores r4 at 0x174.
    virtual TBOOL Unk7F0803DC(TINT a_iState) __asm__("fn_7F0803DC"); // slot 95: returns 1
    virtual void Unk7F07CB10(TFLOAT a_fScale) __asm__("fn_7F07CB10"); // slot 96
    virtual TINT Unk7F08045C() __asm__("fn_7F08045C"); // slot 97: APropBreakable subtracts its result
    virtual void Unk7F07DD00(TINT a_iUnk, const TVector4 *a_pUnk) __asm__("fn_7F07DD00"); // slot 98
    virtual void Unk7F07E24C() __asm__("fn_7F07E24C"); // slot 99
    virtual void Unk7F07E374(const TVector4 &a_rcDirection) __asm__("fn_7F07E374"); // slot 100: AEnemy passes a direction on
    virtual void Unk7F07E49C(const TVector4 &a_rcDirection) __asm__("fn_7F07E49C"); // slot 101: AEnemy passes a direction on
    virtual void Unk7F07E5C4(TINT a_iState, const TVector4 &a_rcTarget) __asm__("fn_7F07E5C4"); // slot 102
    // Slot 103: a jump of type a_iType (the state at 0x280 when 0).
    virtual void Unk7F07F1A4(TINT a_iType); // slot 103
    virtual TBOOL Unk7F080464() __asm__("fn_7F080464"); // slot 104
    virtual TBOOL Unk7F08046C() __asm__("fn_7F08046C"); // slot 105
    virtual TBOOL Unk7F07EA70() __asm__("fn_7F07EA70"); // slot 106
    virtual TINT Unk7F080474() __asm__("fn_7F080474"); // slot 107: AGhost's fn_7F0D945C and AGhostGuard's override return r3
    virtual void Unk7F08047C(TFLOAT a_fUnk) __asm__("fn_7F08047C"); // slot 108
    virtual void Unk7F07F678(TINT a_iUnk) __asm__("fn_7F07F678"); // slot 109: fn_7F07F678 reads r4
    virtual TFLOAT Unk7F07FA60() __asm__("fn_7F07FA60"); // slot 110
    virtual TINT Unk7F080484() __asm__("fn_7F080484"); // slot 111: the original returns 1
    // Slot 112: fn_7F07B414 passes 1 and the other entity, or 0 and TNULL;
    // AEnemy and AGhost pass r5 on untouched.
    virtual void Unk7F07FC00(TINT a_iOn, TObject *a_pOther); // slot 112
    virtual void Unk7F08048C() __asm__("fn_7F08048C"); // slot 113
    // fn_7F10AAC8 compares this slot's float result with the task's time.
    virtual void Unk7F080490(TINT a_iUnk) __asm__("fn_7F080490"); // slot 114: returns nothing (the overrides leave f1 alone)
    virtual TFLOAT Unk7F080494() __asm__("fn_7F080494"); // slot 115
    virtual TBOOL Unk7F0804A0() __asm__("fn_7F0804A0"); // slot 116: returns 1
    virtual TINT Unk7F0804A8() __asm__("fn_7F0804A8"); // slot 117
    virtual void Unk7F0804B0(TINT a_iUnk) __asm__("fn_7F0804B0"); // slot 118
    virtual TINT Unk7F0804B8() __asm__("fn_7F0804B8"); // slot 119
    virtual void Unk7F0804C0() __asm__("fn_7F0804C0"); // slot 120
    virtual void Unk7F0804C4() __asm__("fn_7F0804C4"); // slot 121
    virtual void Unk7F07DA44(TINT a_iUnk) __asm__("fn_7F07DA44"); // slot 122
    virtual void *Unk7F0804D0() __asm__("fn_7F0804D0"); // slot 123
    virtual TFLOAT Unk7F0804E0() __asm__("fn_7F0804E0"); // slot 124
    virtual TFLOAT Unk7F0804EC() __asm__("fn_7F0804EC"); // slot 125
    // fn_7F07BE88 writes a four-float vector through r5 (the state in r4
    // selects which of two colour tables to copy); AGhostPirate's slot-126
    // override reads both.
    virtual void Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut) __asm__("fn_7F07BE88"); // slot 126
    virtual TFLOAT Unk7F0804F8() __asm__("fn_7F0804F8"); // slot 127
    virtual TVector4 Unk7F080504() __asm__("fn_7F080504"); // slot 128
    virtual TBOOL Unk7F07B170() __asm__("fn_7F07B170"); // slot 129: 0 in states 0-2 and 15-16, else 1
    virtual void Unk7F079A08() __asm__("fn_7F079A08"); // slot 130
    // Slot 11 passes the delta time; nothing reads it.
    virtual void Unk7F079990(TFLOAT a_fDeltaTime) __asm__("fn_7F079990"); // slot 131
    virtual void Unk7F07A364(TFLOAT a_fDeltaTime) __asm__("fn_7F07A364"); // slot 132
    virtual void Unk7F07C2F0(TINT a_iUnk = 0) __asm__("fn_7F07C2F0"); // slot 133 (fn_7F07C2F0 reads r4)
    virtual void *Unk7F079730() __asm__("fn_7F079730"); // slot 134: fn_7F0F7988 returns the new behaviour
    virtual void *Unk7F079814() __asm__("fn_7F079814"); // slot 135
    virtual void Unk7F0797A4() __asm__("fn_7F0797A4"); // slot 136
    virtual void *Unk7F079888() __asm__("fn_7F079888"); // slot 137
    virtual void Unk7F080534(class AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk) __asm__("fn_7F080534"); // slot 138: fn_7F07B334 passes the breakpoint (r4) and an entry's word at 0xC (r5); APhaseSoldier reads r4, the enemies r5
    virtual void Unk7F080538(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry) __asm__("fn_7F080538"); // slot 139
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry) __asm__("fn_7F07BB8C"); // slot 140
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime) __asm__("fn_7F07C86C"); // slot 141
    // AGhostRat's override fn_7F0F7D64 tests r4, and its schedule passes 0
    // or 1; the base declaration must have that argument.
    virtual void Unk7F07F5BC(TINT a_iUnk) __asm__("fn_7F07F5BC"); // slot 142
    virtual TINT Unk7F080548() __asm__("fn_7F080548"); // slot 143
    virtual void Unk7F07BFF8(TFLOAT a_fDeltaTime) __asm__("fn_7F07BFF8"); // slot 144: reads f1
    void Unk7F07FAF0() __asm__("fn_7F07FAF0");
    // Moves by a_rcMove against the world: returns the move made, writes the
    // new position to a_rvPosition and the hits to a_pHits when it is not
    // TNULL (AGndMotorComponent's fn_7F0B7290 passes TNULL once).
    TVector4 Unk7F0777E4(TVector4 a_vMove, TVector4 &a_rvPosition, TUnkRecordArray *a_pHits) __asm__("fn_7F0777E4");
    // The slide along the walls hit by a_rvMove from a_rcStart (up to 10
    // normals); returns whether a move is left.
    TBOOL Unk7F078188(const TVector4 &a_rcStart, TVector4 &a_rvMove, TUnkRecordArray *a_pHits) __asm__("fn_7F078188");
    // The position for a centre: a_rcCentre raised by the box's half height.
    void Unk7F078B88(const TVector4 &a_rcCentre, TVector4 &a_rOut);
    TINT Unk7F07CC04() __asm__("fn_7F07CC04");
    // Returns the state it settles on.
    TINT Unk7F07DBD4(TINT a_iState, TINT a_iSet, const TVector4 *a_pTarget);
    // The distance from the camera (ACamera's overlay helper, the HUD bar).
    TFLOAT Unk7F07E8F8();
    // The offset from the camera.
    TVector4 Unk7F07E9D4();
    void Unk7F07F95C(TVector4 &a_rOut) __asm__("fn_7F07F95C");
    void Unk7F07D8B4(TFLOAT a_fDeltaTime) __asm__("fn_7F07D8B4");
    void Unk7F07F010(TINT a_iIndex, TINT a_iOn) __asm__("fn_7F07F010");
    // Samples the trail a_iIndex (the slot-11 update calls it).
    void Unk7F07EC88(TINT a_iIndex, TFLOAT a_fDeltaTime) __asm__("fn_7F07EC88");
    void Unk7F079918(TINT a_iForce) __asm__("fn_7F079918");
    // The animation listener at 0x210 calls this (fn_7F07F624 connects it).
    static TBOOL Unk7F07B314(void *a_pCaller, void *a_pOwner, void *a_pData) __asm__("fn_7F07B314");
    TBOOL Unk7F07B334(AAnimationBreakpoint *a_pBreakpoint, class TUnk7F19D954Data *a_pList) __asm__("fn_7F07B334");

    // Component setup helpers (their code is in game/ANTCharEntity.cpp).
    void Unk7F079494() __asm__("fn_7F079494");
    void Unk7F0794EC() __asm__("fn_7F0794EC");
    void Unk7F079564() __asm__("fn_7F079564");
    void Unk7F07A5C4(TINT a_iUnk) __asm__("fn_7F07A5C4");
    void Unk7F07B1D0();
    TPString8 Unk7F07C1C8(TINT a_iMove);
    void Unk7F07F624() __asm__("fn_7F07F624");
    // The state at 0x174 (the player characters' weapon). Read through the
    // getter, `GetUnk174() == 0 || GetUnk174() == 1` keeps two compares as
    // in ADanny's breakpoint handler (written on the member, GCC folds it
    // into one unsigned compare).
    // Read through a getter by AGhost (the call keeps `this` in a register).
    TINT GetUnk2B4() const { return m_iUnk2B4; }
    TINT GetUnk174() const { return m_iUnk174; }

    TFLOAT m_fUnk150;        // 0x150
    TFLOAT m_fUnk154;        // 0x154
    TFLOAT m_fUnk158;        // 0x158: copied from the rat's tuning data
    TFLOAT m_fUnk15C;        // 0x15C: movement speed
    TFLOAT m_fUnk160;        // 0x160 (read by the player behaviours)
    // AWeaponShrinkGun reads the aiming target here and calls this function
    // on the entity when no effect is active.
    void Unk7F099414() __asm__("fn_7F099414");

    TINT m_iUnk164;                // 0x164
    TFLOAT m_fUnk168;              // 0x168
    ANTWorldEntity *m_pUnk16C;     // 0x16C
    void *m_pUnk170;               // 0x170: the Doomsday trooper's behaviour
    TINT m_iUnk174;          // 0x174: a state ATimmyBehaviour switches on
    TFLOAT m_fUnk178;        // 0x178: the escort's event cooldown
    TINT m_iUnk17C;          // 0x17C (AEnemy's 0x18C)
    TINT m_iUnk180;          // 0x180 (AEnemy's 0x190)
    class AHudElement *m_pUnk184; // 0x184: a message box on the HUD
    TINT m_iUnk188;          // 0x188
    TUINT8 m_aUnk18C[4];     // 0x18C..0x18F
    TINT m_iUnk190;          // 0x190: set by AGiantClam
    TUINT8 m_aUnk194[0x18];  // 0x194..0x1AB
    TINT m_iUnk1AC;          // 0x1AC: decremented by AGhostRat's helper
    TUINT8 m_aUnk1B0[0x60];  // 0x1B0..0x20F
    TGenericListener m_oListener210; // 0x210..0x223: the model's event listener
    void *m_pUnk224;          // 0x224
    TFLOAT m_fUnk228;        // 0x228
    TINT m_iUnk22C;          // 0x22C: set to 1 on a character in a death zone
    TFLOAT m_fUnk230;        // 0x230: counted down by slot 132
    TFLOAT m_fUnk234;        // 0x234
    TFLOAT m_fUnk238;        // 0x238: the scale slot 132 starts from
    TFLOAT m_fUnk23C;        // 0x23C: the scale it moves to
    TFLOAT m_fUnk240;        // 0x240 (0x250 in AEnemy's 0x10-based entities): the current scale
    TUINT8 m_aUnk244[0xC];   // 0x244..0x24F
    TVector4 m_vUnk250;      // 0x250: the model's full-size scale
    TFLOAT m_fUnk260;        // 0x260: the time spent scaling
    TUINT8 m_aUnk264[0x270 - 0x264]; // 0x264..0x26F
    TVector4 m_vUnk270;      // 0x270..0x27F: the offset to the target
    TINT m_iUnk280;          // 0x280: Jack clears it in slot 140
    TINT m_iUnk284;          // 0x284
    TINT m_iUnk288;          // 0x288
    TINT m_iUnk28C;          // 0x28C
    TFLOAT m_fUnk290;        // 0x290
    TINT m_iUnk294;          // 0x294: ACalamitousBehaviour tests it with m_iUnk180; ACrockerBehaviour's slot 14 reads it
    // The two weapon-swing trails (made by fn_7F07F010, sampled by
    // fn_7F07EC88): their state blocks and their lists of samples.
    // APropPlayerTeleport and AProjectileVlad test the second state.
    TUnkTrailState *m_apUnk298[2];          // 0x298
    T2SList<TUnkTrailNode> *m_apUnk2A0[2];   // 0x2A0
    TFLOAT m_fUnk2A8;        // 0x2A8
    TFLOAT m_fUnk2AC;        // 0x2AC
    TINT m_iUnk2B0;          // 0x2B0
    TINT m_iUnk2B4;          // 0x2B4: blocks AGhostRat's interrupt
    // The entity whose component list AGiantClam walks (its TObject
    // subobject is at +0x18); main's padding covered 0x2B8..0x2CF.
    TObject *m_pUnk2B8;      // 0x2B8
    TINT m_iUnk2BC;          // 0x2BC
    TINT m_iUnk2C0;          // 0x2C0: Goddard copies a bone index here
    TINT m_iUnk2C4;          // 0x2C4
    TFLOAT m_fUnk2C8;        // 0x2C8
    TINT m_iUnk2CC;          // 0x2CC: set with m_iUnk22C by ADeathZone
    TVector4 m_vUnk2D0;      // 0x2D0: APropPlayerTeleport's new position
};

inline ANTCharEntity::ANTCharEntity()
{
}

#endif
