#ifndef GAME_ACROCKER_H
#define GAME_ACROCKER_H

#include "game/AEnemyBoss.h"
#include "game/AModelInstance.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/TUnk7F1E2298.h"
#include "game/TUnk7F1F6E64.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

class AAnimationBreakpoint;
class ACrockerBehaviour;
class ACrockerSchedule;
class APlayerEntity;
class TUnk7F10F500;
class TUnk7F110914;
class TUnk7F110AD4;

// A boss with a wand, whose stages switch between power drain, rapid
// missiles, toy blasts and grunt spawning. It is 0x690 bytes, aligned to 16,
// and its parent is AEnemyBoss. Its vtable is lbl_80070A40, its main table
// lbl_80070498 and its TUnk7F13ED24 table lbl_80070478. The code is in
// src/game/ACrocker.cpp (was game/Unk7F10AF08.cpp).
class ASSeq;

class ACrocker : public AEnemyBoss {
    TDECLARE_CLASS();

public:
    ACrocker();
    virtual ~ACrocker(); // slot 1

    virtual TBOOL Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3); // slot 6
    virtual TBOOL Unk7(TINT a_iMode, void *a_pInstance, TFLOAT a_fDeltaTime); // slot 7
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F082814(TBOOL a_bOn); // slot 19
    virtual void Unk7F083C50(); // slot 22
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual TVector4 Unk7F0847A8(); // slot 29
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F084654(); // slot 35
    virtual void Unk7F084708(); // slot 55
    virtual void Unk7F07C2F0(TINT a_iUnk = 0); // slot 133
    virtual void *Unk7F079730(); // slot 134
    virtual void Unk7F0797A4(); // slot 136
    virtual void Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime); // slot 141
    virtual void Unk7F07BFF8(TFLOAT a_fDeltaTime); // slot 144
    virtual TINT Unk145(); // slot 145

    // Non-virtual helpers.
    void Unk7F10CDF8();
    void Unk7F10CEA4();
    static void Unk7F10D084(void *a_pArg);
    void Unk7F10D0BC();
    void Unk7F10D0FC(TBOOL a_bOn);
    ACrockerBehaviour *Unk7F10D1C4();
    void Unk7F10D23C();
    void Unk7F10D3A4(TINT a_iUnk1, void *a_pUnk, TINT a_iUnk2);
    void Unk7F10E3CC();
    APlayerEntity *Unk7F10E47C(); // the closest player not yet targeted
    void Unk7F10E594();
    void Unk7F10E6CC(TFLOAT a_fDeltaTime);
    void Unk7F10E7A8(TINT a_iEffect);
    void Unk7F10E89C();
    void Unk7F10E9D8();
    void Unk7F10EA24();
    void Unk7F10EA60(TINT *a_pCount, ANTWorldEntity **a_pEntities) const;
    void Unk7F10EB40(TINT a_iUnk);
    TBOOL Unk7F10EBA8() const;
    TBOOL Unk7F10EBC4() const;
    void Unk7F10EC74(TVector4 &a_rOut) const;
    void Unk7F10ED68(TVector4 &a_rOut1, TVector4 &a_rOut2);
    void Unk7F10F194(TINT a_iHand);
    void Unk7F10FD78();
    void Unk7F10F3E4();
    TBOOL Unk7F10F0B0() const;
    TBOOL Unk7F10F14C() const;
    void Unk7F10F16C(TFLOAT a_fValue);
    TBOOL Unk7F10F174() const;
    void Unk7F10FDD4(TFLOAT a_fDeltaTime);
    void Unk7F10FFF0();
    void Unk7F1104A4(TBOOL a_bOn);
    void Unk7F11051C();
    void Unk7F111010();

    TINT m_iUnk410;                        // 0x410: stage
    TINT m_iUnk414;                        // 0x414: action
    TINT m_iUnk418;                        // 0x418: left-hand bone
    TINT m_iUnk41C;                        // 0x41C: right-hand bone
    TINT m_iUnk420;                        // 0x420: left wand bone
    TINT m_iUnk424;                        // 0x424: right wand bone
    TINT m_iUnk428;                        // 0x428: the wand's missile locator bone
    TINT m_iUnk42C;                        // 0x42C
    TUINT8 m_aUnk430[0x10];                // 0x430..0x43F
    TINT m_aiUnk440[3];                    // 0x440..0x44B: player slots
    TINT m_iUnk44C;                        // 0x44C: -1 at first
    TINT m_iUnk450;                        // 0x450: spawn counts
    TINT m_iUnk454;
    TINT m_iUnk458;
    TUINT8 m_aUnk45C[0x4];
    // 0x460..0x54F: the spawn points of each stage (5, 5 and 4 are used).
    // The constructor's empty 3x5 loop is this array's TVector4 constructor.
    TVector4 m_aavUnk460[3][5];
    TFLOAT m_fUnk550;                      // 0x550
    AParticleSystemGeneric *m_pUnk554;            // 0x554: the active effect
    TINT m_iUnk558;                        // 0x558: its kind
    TRef<AModelInstance> m_oWand560;       // 0x55C: wand model
    TRef<AModelInstance> m_oWand55C;       // 0x560: wand model
    TRef<AModelInstance> m_oRecharge564;   // 0x564: recharge effect model
    TFLOAT m_fUnk568;                      // 0x568
    TINT m_iUnk56C;                        // 0x56C: pelvis bone
    TUnk7F1F6E64 m_oUnk570;                // 0x570
    TINT m_iUnk584;                        // 0x584: right-foot bone
    TINT m_iUnk588;                        // 0x588: left-foot bone
    AParticleSystemGeneric *m_pUnk58C;            // 0x58C: shield effect
    AParticleSystemGeneric *m_pUnk590;            // 0x590: shield effect
    TUINT8 m_aUnk594[0xC];                // 0x594..0x5AF
    TVector4 m_vUnk5A0;                    // 0x5A0
    TUnk7F1E2298 m_oUnk5B0;                // 0x5B0
    TUINT8 m_aUnk5F4[0xC];                 // 0x5F4..0x5FF
    TVector4 m_vUnk600;                    // 0x600
    TVector4 m_vUnk610;                    // 0x610: aim point
    TVector4 m_vUnk620;                    // 0x620: aim direction
    TBOOL m_bUnk630;                       // 0x630
    TINT m_iUnk634;                        // 0x634
    TINT m_iUnk638;                        // 0x638
    TFLOAT m_fUnk63C;                      // 0x63C
    TVector4 m_vUnk640;                    // 0x640: strafe point
    TVector4 m_vUnk650;                    // 0x650: strafe direction
    TFLOAT m_fUnk660;                      // 0x660
    TINT m_iUnk664;                        // 0x664
    TBOOL m_bUnk668;                       // 0x668
    TFLOAT m_fUnk66C;                      // 0x66C
    TFLOAT m_fUnk670;                      // 0x670
    TUnk7F10F500 *m_pUnk674;               // 0x674
    TUnk7F110914 *m_pUnk678;               // 0x678: waypoint records
    TUnk7F110AD4 *m_pUnk67C;               // 0x67C: the waypoint chooser
    TINT m_iUnk680;                        // 0x680: sound
    TUINT8 m_aUnk684[0xC];                 // 0x684..0x68F

    // Stand-ins for inline functions the linker removed (defined in
    // ACrocker.cpp): their 0.9f and 0.5f end the original's .rodata.
    TFLOAT UnkStrippedConstant1() TSTRIPPED;
    TFLOAT UnkStrippedConstant2() TSTRIPPED;
};

// The time limit of the stage-1 pattern: 11.5 at stage 2, else 8.5 (defined
// in ACrocker's unit, used by ACrockerSchedule).
TFLOAT Unk7F110898(const ACrocker *a_pBoss);

#endif
