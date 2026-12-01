#ifndef GAME_AGHOST_H
#define GAME_AGHOST_H
class AAnimationBreakpoint;

#include "game/AEnemy.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class TPString8;
class AWeaponGhostPhaseable;

class AAnimationBreakpointFrame;

// The shared ghost base (0x470 bytes, TClass parent AEnemy). Its unit,
// game/Unk7F0D6434.cpp, is still the original's code. Only the slots and
// members the derived ghost units use are declared here. The overrides and
// new slots come from tools/vtdecl.py on lbl_80063FB0 against AEnemy's
// lbl_8005C838; the primary vtable is lbl_80064578 and the TUnk7F13ED24
// base's is lbl_80063F90. Slot 55 is pure in this class.
class AGhost : public AEnemy {
    TDECLARE_CLASS();

public:
    AGhost(const TPString8 &a_rName) __asm__("fn_7F0D6458");
    virtual ~AGhost();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F0D6AF8"); // slot 11
    virtual void Unk7F084610() __asm__("fn_7F0D9088"); // slot 16
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F0D6CD8"); // slot 33
    virtual void Unk7F084690() __asm__("fn_7F0D7568"); // slot 46
    virtual void Unk7F084708() = 0; // slot 55: pure here
    virtual TINT Unk7F08470C() __asm__("fn_7F0D93F4"); // slot 56
    virtual TFLOAT Unk7F07FAB0() __asm__("fn_7F0D9494"); // slot 87
    virtual TBOOL Unk7F0803DC(TINT a_iState) __asm__("fn_7F0D817C"); // slot 95: fn_7F0D817C reads r4
    virtual TINT Unk7F080474() __asm__("fn_7F0D945C"); // slot 107: fn_7F0D945C returns r3
    virtual TINT Unk7F080484() __asm__("fn_7F0D9478"); // slot 111
    virtual void Unk7F07FC00() __asm__("fn_7F0D8E8C"); // slot 112
    virtual void Unk7F08048C() __asm__("fn_7F0D8CD4"); // slot 113
    virtual TFLOAT Unk7F080490(TINT a_iUnk) __asm__("fn_7F0D8E0C"); // slot 114
    virtual TFLOAT Unk7F080494() __asm__("fn_7F0D946C"); // slot 115
    virtual void Unk7F0804C0() __asm__("fn_7F0D7B04"); // slot 120
    virtual void Unk7F0804C4() __asm__("fn_7F0D9480"); // slot 121
    virtual void Unk7F07A364() __asm__("fn_7F0D804C"); // slot 132
    virtual void Unk7F07C2F0(TINT a_iUnk) __asm__("fn_7F0D825C"); // slot 133 (fn_7F0D825C reads r4)
    virtual void *Unk7F079730() __asm__("fn_7F0D6928"); // slot 134
    virtual void Unk7F0797A4() __asm__("fn_7F0D69A0"); // slot 136
    virtual void Unk7F080534(class AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk) __asm__("fn_7F0D84E4"); // slot 138
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry) __asm__("fn_7F0D839C"); // slot 140
    virtual void Unk7F0BCCC0(TINT a_iUnk) __asm__("fn_7F0D6A14"); // slot 147
    virtual void Unk7F0BE57C(TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F0D713C"); // slot 152
    virtual void Unk7F0C0834() __asm__("fn_7F0D6F10"); // slot 155
    virtual TINT Unk7F0BE9C8() __asm__("fn_7F0D81DC"); // slot 157
    virtual void Unk7F0BE470() __asm__("fn_7F0D75C8"); // slot 166
    virtual void Unk7F0BF248() __asm__("fn_7F0D80A4"); // slot 167
    virtual void Unk7F0BF42C() __asm__("fn_7F0D80FC"); // slot 168
    virtual void Unk7F0BEED0() __asm__("fn_7F0D8224"); // slot 171
    virtual void Unk7F0C0908(ANTWorldEntity *a_pEntity, TINT a_iUnk) __asm__("fn_7F0D8B6C"); // slot 174 (fn_7F0D8B6C reads r4/r5)
    virtual void Unk7F0BD6E0() __asm__("fn_7F0D6EC4"); // slot 176
    virtual void Unk7F0D71A4() __asm__("fn_7F0D71A4"); // slot 179
    virtual void Unk7F0D76A4() __asm__("fn_7F0D76A4"); // slot 180
    virtual void Unk7F0D9464() __asm__("fn_7F0D9464"); // slot 181
    virtual void Unk7F0D6570() __asm__("fn_7F0D6570"); // slot 182
    virtual void Unk7F0D65B0() __asm__("fn_7F0D65B0"); // slot 183

    void Unk7F0D7B20(TINT a_iUnk) __asm__("fn_7F0D7B20");
    TBOOL Unk7F0D7F5C() __asm__("fn_7F0D7F5C");

    // The ghost's weapon: AGhostGeneric has a mace, AGhostGuard a baton.
    AWeaponGhostPhaseable *m_pUnk400; // 0x400
    TINT m_iUnk404;            // 0x404: bone index of the mace locator
    TFLOAT m_fUnk408;          // 0x408: read as a float by AGhostBehaviour
    TINT m_iUnk40C;            // 0x40C
    TINT m_iUnk410;            // 0x410
    TINT m_iUnk414;            // 0x414
    TINT m_iUnk418;            // 0x418
    TINT m_iUnk41C;            // 0x41C: bone index of the second locator
    TUINT m_uiUnk420;          // 0x420
    TFLOAT m_fUnk424;          // 0x424
    TINT m_iUnk428;           // 0x428
    void *m_pUnk42C;           // 0x42C: the possessed target
    TINT m_iUnk430;            // 0x430
    TUINT8 m_aUnk434[0x1C];    // 0x434..0x44F
    TVector4 m_vUnk450;         // 0x450
    TUINT8 m_aUnk460[0x10];    // 0x460..0x46F
};

#endif
