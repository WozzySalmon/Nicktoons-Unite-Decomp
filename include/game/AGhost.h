#ifndef GAME_AGHOST_H
#define GAME_AGHOST_H
class AAnimationBreakpoint;

#include "game/AEnemy.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class TPString8;
class AWeaponGhostPhaseable;

class AAnimationBreakpointFrame;

// The shared ghost base (0x470 bytes, TClass parent AEnemy), the common
// parent of the ghost enemies. Its code is in src/game/AGhost.cpp. The
// overrides and new slots come from tools/vtdecl.py on lbl_80063FB0 against
// AEnemy's lbl_8005C838; the TObject vtable is lbl_80064578 and the
// ATriggerUtil base's is lbl_80063F90. Slot 55 is pure in this class.
class AGhost : public AEnemy {
    TDECLARE_CLASS();

public:
    AGhost(const TPString8 &a_rName);
    virtual ~AGhost();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084610(class ACollisionObject *a_pUnk); // slot 16
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F084690(); // slot 46
    virtual void UpdateAttachments() = 0; // slot 55: pure here
    virtual TINT Unk7F08470C(); // slot 56
    virtual TFLOAT Unk7F07FAB0(); // slot 87
    virtual TBOOL SetWeapon(TINT a_iState); // slot 95
    virtual TINT Unk7F080474(); // slot 107
    virtual TINT CanBeControlled(); // slot 111
    virtual void SetControlled(TINT a_iUnk, TObject *a_pOther); // slot 112
    virtual void Unk7F08048C(); // slot 113
    virtual void Unk7F080490(TINT a_iUnk); // slot 114
    virtual TFLOAT Unk7F080494(); // slot 115
    virtual void Unk7F0804C0(); // slot 120
    virtual void Unk7F0804C4(); // slot 121
    virtual void UpdateScale(TFLOAT a_fDeltaTime); // slot 132
    virtual void PlayStateAnimation(TINT a_iUnk); // slot 133
    virtual void *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147
    virtual void Unk7F0BE57C(TFLOAT a_fUnk1, TFLOAT a_fUnk2); // slot 152
    virtual void Unk7F0C0834(ANTWorldEntity *a_pEntity, TINT a_iUnk); // slot 155
    virtual TINT Unk7F0BE9C8(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4); // slot 157
    virtual void Unk7F0BE470(); // slot 166
    virtual void Unk7F0BF248(); // slot 167
    virtual void Unk7F0BF42C(); // slot 168
    virtual void Unk7F0BEED0(); // slot 171
    virtual void Unk7F0C0908(ANTWorldEntity *a_pEntity, TINT a_iUnk); // slot 174
    virtual TINT Unk7F0BD6E0(); // slot 176: returns 0 or 1
    virtual void Unk7F0D71A4(TINT a_iUnk1, TINT a_iUnk2, const TVector4 *a_pVector); // slot 179
    virtual void Unk7F0D76A4(TINT a_iUnk); // slot 180
    virtual void Unk7F0D9464(TINT a_iUnk); // slot 181: sets m_iUnk434
    virtual void Unk7F0D6570(); // slot 182
    virtual void Unk7F0D65B0(); // slot 183

    void Unk7F0D77A8(TFLOAT a_fDeltaTime);
    TFLOAT Unk7F0D7840();
    void Unk7F0D79B4(TINT a_iUnk);
    void Unk7F0D7B20(TINT a_iUnk);
    TBOOL Unk7F0D7F5C();
    TBOOL Unk7F0D8158(void *a_pEntity);
    void Unk7F0D8904();
    void Unk7F0D8EE0();
    void Unk7F0D9034();

    // Inline: slot 179 tests the state twice through it (two `cmpwi`s
    // instead of GCC's folded range check). Defined after the class: a
    // definition in the class body is also emitted out of line in this
    // class's own unit (-fno-weak), which the original doesn't have.
    TINT GetUnk430() const TSTRIPPED;

    // The ghost's weapon: AGhostGeneric has a mace, AGhostGuard a baton.
    AWeaponGhostPhaseable *m_pUnk400; // 0x400
    TINT m_iUnk404;            // 0x404: bone index of the mace locator
    // The constructor stores 0 here as an integer; AGhostBehaviour reads
    // the word as a float through its own view of the owner.
    TINT m_iUnk408;            // 0x408
    TINT m_iUnk40C;            // 0x40C
    TINT m_iUnk410;            // 0x410
    TINT m_iUnk414;            // 0x414
    TFLOAT m_fUnk418;          // 0x418
    TINT m_iUnk41C;            // 0x41C: bone index of the second locator
    TUINT m_uiUnk420;          // 0x420
    TFLOAT m_fUnk424;          // 0x424
    TINT m_iUnk428;            // 0x428
    void *m_pUnk42C;           // 0x42C: the possessed target
    TINT m_iUnk430;            // 0x430
    TINT m_iUnk434;            // 0x434: slot 107's result
    TFLOAT m_fUnk438;          // 0x438
    TFLOAT m_fUnk43C;          // 0x43C
    TINT m_iUnk440;            // 0x440
    TFLOAT m_fUnk444;          // 0x444
    TUINT8 m_aUnk448[0x8];     // 0x448..0x44F
    TVector4 m_vUnk450;        // 0x450
    class TUnk800A6170Effect *m_pUnk460; // 0x460: the ribbon effect
    TFLOAT m_fUnk464;          // 0x464
    TFLOAT m_fUnk468;          // 0x468
    TUINT8 m_aUnk46C[0x4];     // 0x46C..0x46F
};

inline TINT AGhost::GetUnk430() const
{
    return m_iUnk430;
}

#endif
