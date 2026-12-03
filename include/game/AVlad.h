#ifndef GAME_AVLAD_H
#define GAME_AVLAD_H

#include "game/AEnemyBoss.h"
#include "game/TUnk7F1E52B8.h"
#include "game/TUnk7F1E939C.h"
#include "game/TUnk7F1E5D34.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"

class AAnimationBreakpoint;
class AAnimationBreakpointFrame;
class AShieldVlad;
class AVladBehaviour;
class AVladSchedule;

// Vlad, the boss (0x510 bytes, align 16). Its main vtable is lbl_80069E90,
// the TUnk7F13ED24 base's lbl_80069E70 and TObject's lbl_8006A440. The code
// is in src/game/AVlad.cpp.
class AVlad : public AEnemyBoss {
    TDECLARE_CLASS();

public:
    AVlad();
    virtual ~AVlad(); // slot 1

    virtual TBOOL Unk6(TINT a_iUnk1, class ASSeq *a_pUnk2, TINT a_iUnk3); // slot 6
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount); // slot 20
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F084690(); // slot 46
    virtual void Unk7F07C2F0(TINT a_iState = 0); // slot 133
    virtual AVladBehaviour *Unk7F079730(); // slot 134
    virtual void Unk7F0797A4(); // slot 136
    virtual void Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT Unk145(); // slot 145
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147
    virtual void Unk7F0BFB04(TINT a_iUnk); // slot 156
    virtual TINT Unk7F0C0840(); // slot 158
    virtual TFLOAT Unk7F0C3D00(); // slot 179
    virtual void Unk7F0EEAF0(); // slot 180

    void Unk7F0EF1FC();
    void Unk7F0EF4A4(TINT a_iState);
    void Unk7F0EF8E8(TFLOAT a_fDeltaTime);
    void Unk7F0EFA14();
    // The current target (from the list at 0x480 or the behaviour's slot 21).
    ANTCharEntity *Unk7F0F04B0();
    void Unk7F0F0EF8();
    void Unk7F0F10B4();
    void Unk7F0F12C0();
    TFLOAT Unk7F0F12F0();


    AShieldVlad *m_pShield410;          // 0x410
    TINT m_iUnk414;                     // 0x414
    TINT m_iUnk418;                     // 0x418
    TINT m_iUnk41C;                     // 0x41C
    TINT m_iUnk420;                     // 0x420: locator index of "c_r_hand"
    TINT m_iUnk424;                     // 0x424: locator index of "c_l_hand"
    TINT m_iUnk428;                     // 0x428: attack sequence, 1..5
    TINT m_iUnk42C;                     // 0x42C: number of live summons
    TINT m_iUnk430;                     // 0x430: next summon's index
    TFLOAT m_fUnk434;                   // 0x434
    TFLOAT m_fUnk438;                   // 0x438
    TFLOAT m_fUnk43C;                   // 0x43C
    TVector4 m_vUnk440;                 // 0x440: the teleport destination
    TVector4 m_vUnk450;                 // 0x450
    ANTWorldEntity *m_apUnk460[4];      // 0x460: the summoned minions
    ANTWorldEntity *m_pUnk470;          // 0x470
    ANTWorldEntity *m_pUnk474;          // 0x474
    ANTWorldEntity *m_pUnk478;          // 0x478
    ANTWorldEntity *m_pUnk47C;          // 0x47C
    T2DynamicVector<ANTWorldEntity *> m_oVec480; // 0x480: nearby characters
    TINT m_iUnk498;                     // 0x498: current attack state
    TUnk7F1E52B8 m_oUnk49C;             // 0x49C
    TUnk7F1E5D34 *m_pUnk4AC;            // 0x4AC
    TUnk7F1E939C m_oUnk4B0;             // 0x4B0
    TUINT8 m_aUnk508[0x8];              // 0x508..0x50F: no code seen using it (ACalamitous also leaves 8 bytes after its copy)
};


#endif
