#ifndef GAME_APLAYERENTITY_H
#define GAME_APLAYERENTITY_H

#include "game/ANTCharEntity.h"
#include "toshi/T2DynamicVector.h"

class TUnk7F0AEAF8;
struct TUnkHudPair;
#include "game/TUnk7F0124B0.h"
class TUnk7F1E6BEC;
class AShield;
class TUnk7F1E5D34;
class TUnk7F1E6BEC;
class APropBomb;
class AAnimationBreakpoint;
class TUnk7F01DBCC;
class TUnk7F0A8010;
class TUnk7F08861C;
class TUnk7F21B410;

// A player entity (0x540 bytes; its unit is game/Unk7F09B16C.cpp, its
// constructor fn_7F09B190). Its own virtual functions, after
// ANTCharEntity's 144, are declared in the order of its main vtable
// (lbl_80058B28, slots 145-198), each under the name of the function in that
// slot; its overrides of earlier slots are not declared. The types are
// guesses (void, no arguments) unless a comment gives the code that shows
// them: fix a slot's type here when your code calls it.
class AWeapon;
class APlayerEntity : public ANTCharEntity {
    TDECLARE_CLASS();

public:

    // The first argument is stored at 0x318, the name goes to ANTCharEntity.
    APlayerEntity(TINT a_iPlayer, const TPString8 &a_rName) __asm__("fn_7F09B190");
    virtual ~APlayerEntity(); // slot 1 (symbols.txt: _._13APlayerEntity)

    // APlayerEntity's overrides of ANTCharEntity's slots (the argument lists
    // are the parent's). Its unit, game/Unk7F09B16C.cpp, is still the
    // original's code; without these, a player class's vtable would hold
    // the parent's functions in these slots.
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F09F7A0"); // slot 14
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount) __asm__("fn_7F0A5820"); // slot 20
    virtual TBOOL Unk7F083358(const TVector4 *a_pPlanes, TINT a_iCount) __asm__("fn_7F0A5740"); // slot 21
    virtual TVector4 *Unk7F084640() __asm__("fn_7F09F6FC"); // slot 28
    virtual TVector4 Unk7F0847A8() __asm__("fn_7F09F718"); // slot 29
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F0A13D8"); // slot 33
    virtual void Unk7F084654() __asm__("fn_7F09B544"); // slot 35
    virtual TINT Unk7F0846AC() __asm__("fn_7F0A76DC"); // slot 50
    virtual TINT Unk7F0803B0() __asm__("fn_7F0A7658"); // slot 82
    virtual TBOOL Unk7F07DB44(TINT a_iUnk) __asm__("fn_7F0A4EBC"); // slot 83
    virtual TBOOL Unk7F07DB8C() __asm__("fn_7F0A7680"); // slot 84
    virtual TINT Unk7F0803D4() __asm__("fn_7F0A7624"); // slot 94
    virtual TINT Unk7F08045C() __asm__("fn_7F0A763C"); // slot 97
    virtual void Unk7F07DD00(TINT a_iUnk, const TVector4 *a_pUnk) __asm__("fn_7F0A61F8"); // slot 98
    virtual TBOOL Unk7F080464() __asm__("fn_7F0A7644"); // slot 104
    virtual TBOOL Unk7F08046C() __asm__("fn_7F0A764C"); // slot 105
    virtual void Unk7F07F678(TINT a_iUnk) __asm__("fn_7F0A4E68"); // slot 109
    virtual void Unk7F07DA44(TINT a_iUnk) __asm__("fn_7F0A33AC"); // slot 122
    virtual TFLOAT Unk7F0804E0() __asm__("fn_7F0A3AEC"); // slot 124
    virtual TFLOAT Unk7F0804EC() __asm__("fn_7F0A3B64"); // slot 125
    virtual void *Unk7F079814() __asm__("fn_7F09B89C"); // slot 135

    virtual TBOOL Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3) __asm__("fn_7F09F92C"); // slot 6
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F09D9F8"); // slot 11
    virtual void Unk7F08461C(TINT a_iUnk) __asm__("fn_7F09BD5C"); // slot 18
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F0A07C4"); // slot 25
    virtual void Unk7F084690() __asm__("fn_7F0A2C20"); // slot 46
    virtual void Unk7F084708() __asm__("fn_7F09D9A8"); // slot 55
    virtual void Unk7F084798(TINT, TINT, TINT) __asm__("fn_7F0A2564"); // slot 68
    virtual TBOOL Unk7F0803DC(TINT a_iState) __asm__("fn_7F0A6EC8"); // slot 95
    virtual void Unk7F07C2F0(TINT a_iUnk = 0) __asm__("fn_7F0A03BC"); // slot 133
    virtual void Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk) __asm__("fn_7F0A1BC4"); // slot 138
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry) __asm__("fn_7F0A20B8"); // slot 140
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime) __asm__("fn_7F0A1DC0"); // slot 141

    // Other functions of this unit that subclasses call.
    TBOOL Unk7F0A6934(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F0A6934");
    void Unk7F09F0B0(TINT a_iUnk) __asm__("fn_7F09F0B0");
    void Unk7F0A43A4() __asm__("fn_7F0A43A4");
    // Takes control of a_pTarget (its slot 33 with 0x8B); 1 when it did.
    TINT Unk7F0A5ACC(ANTCharEntity *a_pTarget) __asm__("fn_7F0A5ACC");
    TINT Unk7F0A6908() __asm__("fn_7F0A6908");

    void Unk7F0A00C4(TUnkHudPair a_oPos, TUnkHudPair a_oSize, TFLOAT a_f0, TFLOAT a_f1,
                     TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6) __asm__("fn_7F0A00C4");
    void Unk7F0A0190(TINT a_iUnk) __asm__("fn_7F0A0190");
    void Unk7F0A43BC() __asm__("fn_7F0A43BC");
    TBOOL Unk7F0A0334(TINT a_iOn) __asm__("fn_7F0A0334");
    TBOOL Unk7F0A0374(TINT a_iOn) __asm__("fn_7F0A0374");
    void Unk7F0A4FAC() __asm__("fn_7F0A4FAC");
    void Unk7F0A62F0(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F0A62F0");
    static void Unk7F0A43C8(void *a_pUnk, TINT a_iSound, void *a_pPlayer) __asm__("fn_7F0A43C8");
    void Unk7F0A31BC() __asm__("fn_7F0A31BC");
    void Unk7F0A2E8C() __asm__("fn_7F0A2E8C");
    void Unk7F09EE1C(TINT a_iOn) __asm__("fn_7F09EE1C");
    void Unk7F09F8C8() __asm__("fn_7F09F8C8");
    void Unk7F0A01F4(TFLOAT a_fDeltaTime) __asm__("fn_7F0A01F4");
    void Unk7F09EE98() __asm__("fn_7F09EE98");
    void Unk7F09D9F8(TFLOAT a_fDeltaTime) __asm__("fn_7F09D9F8");
    TINT Unk7F09F92C(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F09F92C");
    // AWeaponPhaseShift reads the weapon state and clears the collision mask.
    TINT Unk7F0A34A8() __asm__("fn_7F0A34A8");
    void Unk7F0A55FC() __asm__("fn_7F0A55FC");
    // TUnk7F01D234's functions (game/ACamera.cpp), called on this object.
    void Unk7F01D468() __asm__("Unk7F01D468__12TUnk7F01D234");
    void Unk7F01D494() __asm__("Unk7F01D494__12TUnk7F01D234");
    // Called by APlayerInputComponent when a controller event stops its repeats.
    void Unk7F09C8C8() __asm__("fn_7F09C8C8");
    void Unk7F0A5668(TINT a_iUnk) __asm__("fn_7F0A5668");
    // Called by AGiantClam when it grabs and releases a player.
    void Unk7F0A5498(TINT a_iUnk) __asm__("fn_7F0A5498");
    TINT Unk7F0A6F0C() __asm__("fn_7F0A6F0C");
    // The shield in this player's 0x3A8 slot (fn_7F0A5660).
    AShield *Unk7F0A5660() __asm__("fn_7F0A5660");
    ANTWorldEntity *Unk7F0A0CE8(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F0A0CE8");
    // Helpers of this unit that its slot 33 (fn_7F0A13D8) calls.
    void Unk7F0A2758(ANTWorldEntity *a_pSender) __asm__("fn_7F0A2758");
    void Unk7F0A2940(ANTWorldEntity *a_pSender) __asm__("fn_7F0A2940");
    // Holds the walker's chains that caught this player (TNULL: freed).
    void Unk7F0A26D0(class TUnk7F1EA950 *a_pChains) __asm__("fn_7F0A26D0");
    void Unk7F0A6334() __asm__("fn_7F0A6334");
    void Unk7F0A30A4() __asm__("fn_7F0A30A4");
    void Unk7F0A3124(class APropSeesaw *a_pSeesaw) __asm__("fn_7F0A3124");
    void Unk7F0A7040(TINT a_iId) __asm__("fn_7F0A7040");
    void Unk7F0A6F44(TINT a_iUnk) __asm__("fn_7F0A6F44");
    // Both take the player only (fn_7F0A52D4 also a direction).
    TINT Unk7F0A52D4(TVector4 *a_pDirection) __asm__("fn_7F0A52D4");
    void Unk7F0A63B8() __asm__("fn_7F0A63B8");
    // True when m_iUnk2E4 and m_iUnk2F4 add up to nothing left (ABob's
    // "FireBubbles" then does nothing).
    TBOOL IsEmpty() const { return m_iUnk2E4 + m_iUnk2F4 <= 0; }
    // ANTCharEntity's slot 33 tests it as a TBOOL before scaling a hit.
    TBOOL HasUnk2F4() const { return m_iUnk2F4 != 0; }
    // True when the player has at least a_iCost of m_iUnk2E4 and isn't busy.
    TBOOL Unk7F0A0C94(TINT a_iCost) __asm__("fn_7F0A0C94");
    // Both clear the player's teleport/harvest state (fn_7F0A33DC,
    // fn_7F0A5E1C), called by APropPlayerTeleport.
    void Unk7F0A33DC() __asm__("fn_7F0A33DC");
    void Unk7F0A69BC(ANTWorldEntity *a_pOwner) __asm__("fn_7F0A69BC");
    TINT Unk7F0A69E0() __asm__("fn_7F0A69E0");
    void Unk7F0A6998(ANTCharEntity *a_pTarget) __asm__("fn_7F0A6998");
    void *Unk7F0A6A04(ANTCharEntity *a_pTarget) __asm__("fn_7F0A6A04");
    void Unk7F0A5E1C() __asm__("fn_7F0A5E1C");

    // fn_7F09B870: adds a component to the list at 0x510.
    void AddComponent(TUnk7F08861C *a_pComponent) __asm__("fn_7F09B870");

    static void Unk7F0A58D0(TVector4 &a_rOut, APlayerEntity *a_pPlayer, const TVector4 &a_rVec) __asm__("fn_7F0A58D0");

    virtual void Unk7F09FC4C(TINT) __asm__("fn_7F09FC4C"); // slot 145: ABob's constructor passes 0
    virtual TBOOL Unk7F0A2B08() __asm__("fn_7F0A2B08"); // slot 146
    virtual TBOOL Unk7F09CFE4() __asm__("fn_7F09CFE4"); // slot 147
    virtual void Unk7F09B9C8(TINT a_iUnk) __asm__("fn_7F09B9C8"); // slot 148
    virtual void Unk7F09C968(TINT) __asm__("fn_7F09C968"); // slot 149
    virtual TINT Unk7F09D14C(TINT a_iOn, TINT a_iRetry) __asm__("fn_7F09D14C"); // slot 150: a_iOn 1 = on, else off (a_iRetry: remember the request when the player can't do it yet)
    virtual void Unk7F0A2D5C() __asm__("fn_7F0A2D5C"); // slot 151
    virtual void Unk7F0A2DE0() __asm__("fn_7F0A2DE0"); // slot 152
    virtual TBOOL Unk7F09C650(TINT a_iUnk, ANTWorldEntity *a_pOther) __asm__("fn_7F09C650"); // slot 153
    virtual TINT Unk7F0A3AE0() __asm__("fn_7F0A3AE0"); // slot 154
    virtual TBOOL Unk7F0A3BDC() __asm__("fn_7F0A3BDC"); // slot 155
    virtual void Unk7F0A3CFC() __asm__("fn_7F0A3CFC"); // slot 156
    virtual void Unk7F0A3D8C(TINT a_iUnk) __asm__("fn_7F0A3D8C"); // slot 157
    virtual TFLOAT Unk158() = 0; // slot 158: pure, returns a float (AJimmy's fn_7F0997C4 loads f1)
    virtual void Unk7F0A7654() __asm__("fn_7F0A7654"); // slot 159
    virtual TBOOL Unk7F0A56A8() __asm__("fn_7F0A56A8"); // slot 160
    virtual void Unk7F0A706C() __asm__("fn_7F0A706C"); // slot 161
    virtual void Unk7F0A76E4(TINT) __asm__("fn_7F0A76E4"); // slot 162
    virtual TBOOL Unk7F09C768(TINT) __asm__("fn_7F09C768"); // slot 163
    virtual TINT Unk7F09BDF0(void *a_pTarget) __asm__("fn_7F09BDF0"); // slot 164: the player tries to use a_pTarget (1 when it did)
    virtual void Unk7F09D298(TINT a_iUnk) __asm__("fn_7F09D298"); // slot 165
    virtual void Unk7F0A2F74() __asm__("fn_7F0A2F74"); // slot 166
    virtual void Unk7F0A76E8() __asm__("fn_7F0A76E8"); // slot 167
    virtual void Unk7F0A76EC(TINT) __asm__("fn_7F0A76EC"); // slot 168
    virtual void Unk7F09D7D0() __asm__("fn_7F09D7D0"); // slot 169
    virtual TINT Unk7F0A76F0() __asm__("fn_7F0A76F0"); // slot 170
    virtual void Unk7F0A76F8() __asm__("fn_7F0A76F8"); // slot 171
    virtual TINT Unk7F0A76FC() __asm__("fn_7F0A76FC"); // slot 172
    // slot 173: scores a_pEntity against the target-finder query (the 16-byte
    // record in game/APlayerEntity.cpp); fn_7F0A0CE8 passes the entity, the
    // query, its mode and a flag. No other unit overrides or calls it.
    virtual void Unk7F09D4EC(ANTWorldEntity *a_pEntity, void *a_pQuery, TINT a_iMode, TINT a_iFlag) __asm__("fn_7F09D4EC"); // slot 173
    virtual void Unk7F09C758() __asm__("fn_7F09C758"); // slot 174
    virtual TBOOL Unk7F09C7FC() __asm__("fn_7F09C7FC"); // slot 175
    virtual void Unk7F0A3240() __asm__("fn_7F0A3240"); // slot 176: AFlyThroughState::OnInsertion calls it
    virtual TBOOL Unk7F0A3260() __asm__("fn_7F0A3260"); // slot 177
    virtual void Unk7F0A3318() __asm__("fn_7F0A3318"); // slot 178
    virtual TBOOL Unk7F0A3E30() __asm__("fn_7F0A3E30"); // slot 179
    virtual TFLOAT Unk7F0A3E70() __asm__("fn_7F0A3E70"); // slot 180
    virtual void Unk7F0A3F30() __asm__("fn_7F0A3F30"); // slot 181
    virtual TBOOL Unk7F0A3F80() __asm__("fn_7F0A3F80"); // slot 182
    virtual TBOOL Unk7F0A4044() __asm__("fn_7F0A4044"); // slot 183
    virtual TBOOL Unk7F0A4120() __asm__("fn_7F0A4120"); // slot 184
    virtual void Unk7F0A41E4() __asm__("fn_7F0A41E4"); // slot 185
    virtual void Unk7F0A428C() __asm__("fn_7F0A428C"); // slot 186
    virtual void Unk7F0A433C(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F0A433C"); // slot 187: reads r4 and f1
    virtual void Unk7F0A7704() __asm__("fn_7F0A7704"); // slot 188
    virtual void Unk7F0A4400(const TVector4 *a_pPos, const TVector4 *a_pDir) __asm__("fn_7F0A4400"); // slot 189: tests r5 for null; ATimmy passes two vectors
    virtual void Unk7F0A46B0() __asm__("fn_7F0A46B0"); // slot 190
    virtual void Unk7F0A4940() __asm__("fn_7F0A4940"); // slot 191
    virtual TBOOL Unk7F0A7708() __asm__("fn_7F0A7708"); // slot 192
    virtual void Unk7F0A7710(TINT) __asm__("fn_7F0A7710"); // slot 193
    virtual AWeapon *Unk7F0A7714() __asm__("fn_7F0A7714"); // slot 194: returns m_pUnk444
    virtual const TCHAR *Unk195() = 0; // slot 195: pure; returns the character's name ("Bob")
    virtual TINT Unk7F0A771C() __asm__("fn_7F0A771C"); // slot 196
    virtual TINT Unk7F0A7724(TINT) __asm__("fn_7F0A7724"); // slot 197
    virtual TINT Unk7F0A772C() __asm__("fn_7F0A772C"); // slot 198 (returns an int)

    TINT m_iUnk2E0;                // 0x2E0: starts at 100
    TINT m_iUnk2E4;               // 0x2E4: AWeaponQuarterBackGear's state test
    TINT m_iUnk2E8;                // 0x2E8
    TFLOAT m_fUnk2EC;              // 0x2EC
    TFLOAT m_fUnk2F0;              // 0x2F0
    TINT m_iUnk2F4;               // 0x2F4: AWeaponQuarterBackGear's state test
    TINT m_iUnk2F8;                // 0x2F8
    TFLOAT m_fUnk2FC;              // 0x2FC
    TFLOAT m_fUnk300;              // 0x300
    TINT m_iUnk304;                // 0x304
    TFLOAT m_fUnk308;              // 0x308
    TFLOAT m_fUnk30C;              // 0x30C
    TINT m_iUnk310;                // 0x310: read by APlayerInputComponent's camera-key handler
    TINT m_iUnk314;                // 0x314: player id copied by APickup2
    TINT m_pUnk318;                // 0x318: the player index used for respawns
    TINT m_iUnk31C;                // 0x31C: animation state (ATimmy's weapon/attack state)
    APropBomb *m_pUnk320;         // 0x320: the bomb a player is carrying
    TUINT8 m_aUnk324[0xC];           // 0x324..0x32F
    TVector4 m_vUnk330;              // 0x330: carried prop transform
    TINT m_iUnk340;                  // 0x340: the player's held prop flag
    TINT m_iUnk344;                  // 0x344
    TUINT8 m_aUnk348[0x350 - 0x348]; // 0x348..0x34F
    TVector4 m_vUnk350;              // 0x350
    TVector4 m_vUnk360;              // 0x360
    TVector4 m_vUnk370;              // 0x370
    TINT m_iUnk380;                  // 0x380
    TFLOAT m_fUnk384;                // 0x384
    TINT m_iUnk388;                  // 0x388
    TFLOAT m_fUnk38C;                // 0x38C
    TINT m_iUnk390;                  // 0x390
    TINT m_iUnk394;                  // 0x394
    TFLOAT m_fUnk398;                // 0x398
    TINT m_iUnk39C;                  // 0x39C
    TINT m_iUnk3A0;                  // 0x3A0: compared with a controller slot (TUnk80195D14::Unk7F1C708C)
    TINT m_iUnk3A4;                  // 0x3A4
    AShield *m_pUnk3A8;              // 0x3A8: the player's shield
    AShield *m_pUnk3AC;              // 0x3AC: the invulnerability shield
    TUnk7F1E6BEC *m_pUnk3B0;         // 0x3B0: a ribbon effect
    TUnk7F1E5D34 *m_pUnk3B4;         // 0x3B4: the hand effect
    TINT m_iUnk3B8;                  // 0x3B8
    TINT m_iUnk3BC;                  // 0x3BC
    TUINT8 m_aUnk3C0[0x4];           // 0x3C0..0x3C3
    TFLOAT m_fUnk3C4;                // 0x3C4
    TINT m_iUnk3C8;                  // 0x3C8: sound handle (AJimmy's slot 159 stops it)
    TINT m_iUnk3CC;                  // 0x3CC
    TINT m_iUnk3D0;                  // 0x3D0
    TINT m_iUnk3D4;                  // 0x3D4
    TFLOAT m_fUnk3D8;                // 0x3D8
    TINT m_iUnk3DC;                  // 0x3DC
    TFLOAT m_fUnk3E0;                // 0x3E0
    TINT m_iUnk3E4;                  // 0x3E4
    TFLOAT m_fUnk3E8;                // 0x3E8
    TUINT8 m_aUnk3EC[0x400 - 0x3EC]; // 0x3EC..0x3FF
    TINT m_iUnk400;                  // 0x400
    TINT m_iUnk404;                  // 0x404
    TFLOAT m_fUnk408;                // 0x408
    TINT m_iUnk40C;                  // 0x40C
    TINT m_iUnk410;                  // 0x410: the ability pod picked up in state 4
    TUINT8 m_aUnk414[0x420 - 0x414]; // 0x414..0x41F
    TVector4 m_vUnk420;              // 0x420: where the player stands to use a pod
    TINT m_iUnk430;                  // 0x430
    TINT m_iUnk434;                  // 0x434
    TUINT8 m_aUnk438[0x43C - 0x438]; // 0x438..0x43B
    TFLOAT m_fUnk43C;                // 0x43C
    TINT m_iUnk440;                  // 0x440: the effect slot (a TUnk7F1F8870 *)
    AWeapon *m_pUnk444;              // 0x444: the weapon in use (Danny stores his ghost fist)
    TINT m_iUnk448;                  // 0x448
    TUnk7F0AEAF8 *m_pUnk44C;       // 0x44C: ADannyBehaviour's slot 25
    TFLOAT m_fUnk450;                // 0x450: Danny's damage scale
    TINT m_iUnk454;                  // 0x454
    TUnk7F01DBCC *m_pUnk458;         // 0x458: the HUD element built by fn_7F09F8C8
    TUnk7F0124B0 m_oUnk45C;          // 0x45C..0x4DB: the HUD message's property block
    TINT m_iUnk4DC;                // 0x4DC: ATriggerCounter's slot 43
    void *m_pUnk4E0;               // 0x4E0: the entity whose slot 24 APlayerInputComponent reads
    TINT m_iUnk4E4;                  // 0x4E4
    TUINT8 m_aUnk4E8[0x4EC - 0x4E8]; // 0x4E8..0x4EB
    TINT m_iUnk4EC;                  // 0x4EC
    TINT m_iUnk4F0;                  // 0x4F0
    TFLOAT m_fUnk4F4;                // 0x4F4
    TINT m_iUnk4F8;                  // 0x4F8
    TUnk7F21B410 *m_pUnk4FC;         // 0x4FC: the "LocationIcon" picture
    TINT m_iUnk500;                  // 0x500
    TFLOAT m_fUnk504;                // 0x504
    TINT m_iUnk508;                  // 0x508
    TINT m_iUnk50C;                  // 0x50C
    T2DynamicVector<TUnk7F08861C *> *m_pUnk510; // 0x510: the five target-finding components
    TUINT8 m_aUnk514[0x518 - 0x514]; // 0x514..0x517
    TFLOAT m_fUnk518;                // 0x518
    TUnk7F0A8010 *m_pUnk51C;         // 0x51C
    TFLOAT m_fUnk520;                // 0x520
    TINT m_iUnk524;                  // 0x524
    TUINT32 m_uiFlags528;            // 0x528: set by AHardDeathZone
    TINT m_iUnk52C;                  // 0x52C
    TFLOAT m_fUnk530;                // 0x530
    TFLOAT m_fUnk534;                // 0x534
    TUINT8 m_aUnk538[0x540 - 0x538]; // 0x538..0x53F (the TClass size is 0x540)
};

#endif
