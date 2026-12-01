#ifndef GAME_ANICKTOONSWORLDSTATE_H
#define GAME_ANICKTOONSWORLDSTATE_H

#include "game/ANTWorldGameState.h"
#include "toshi/TInputDeviceController.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk801956A0.h"

// The object at ANickToonsWorldState+0x64 (named after one of its
// functions); its functions keep their addresses' names.
class TUnk7F071634 {
public:
    void Unk7F071634(TFLOAT a_fValue) __asm__("fn_7F071634");
    void Unk7F071664(TFLOAT a_fValue) __asm__("fn_7F071664");
    void Unk7F07123C(TFLOAT a_fValue) __asm__("fn_7F07123C");
    void Unk7F0714CC(TFLOAT a_fValue) __asm__("fn_7F0714CC");

    TUINT8 m_aUnk00[0x160];
    TINT m_iUnk160;
};

// A pair of values that fn_7F06F36C builds from an input event. The
// original copies the pair with word loads and stores, so the fields are
// unions and its copy constructor copies the words.
class TUnk7F06F36C {
public:
    TUnk7F06F36C() {}
    TUnk7F06F36C(const TUnk7F06F36C &a_rOther)
        : m_uiUnk0(a_rOther.m_uiUnk0), m_uiUnk4(a_rOther.m_uiUnk4) {}

    union {
        TFLOAT m_fUnk0;  // 0x0
        TUINT32 m_uiUnk0;
    };
    union {
        TFLOAT m_fUnk4;  // 0x4
        TUINT32 m_uiUnk4;
    };
};

// Singletons the world state's command handler uses, with only what it
// calls (TUnk801956A0 is in its own header).

class TPString8;

class TUnk80195730 {
public:
    // The vtable slots the front end calls. Declared pure so this unit's
    // users don't emit a second copy of the manager's vtable.
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;

    void Unk7F03CBE8(TINT a_iValue) __asm__("fn_7F03CBE8");
    void Unk7F03E060(TPString8 *a_pName, TINT a_iUnk) __asm__("fn_7F03E060");
    void Unk7F03E1AC(TINT a_iUnk) __asm__("fn_7F03E1AC");
    TINT Unk7F03E3B8() __asm__("fn_7F03E3B8");

    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195730 *ms_pSingleton __asm__("lbl_80195730");
};

// ANickToonsWorldState is 0x12C bytes; only the parts the functions in
// this unit use are declared. The class's own TClass is registered in
// game/Unk7F06D3C0.cpp.
class ANickToonsWorldState : public ANTWorldGameState {
public:
    // The ANickToonsWorldState vtable is emitted in that class's own unit;
    // declaring this as a plain member here avoids a second copy.
    TBOOL Unk7F06F144(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F06F144");
    TBOOL Unk7F06F2A4(const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F06F2A4");
    TBOOL Unk7F06E314(TINT a_iCommand) __asm__("fn_7F06E314");
    void Unk7F06E42C(TInputDevice *a_pDevice) __asm__("fn_7F06E42C");
    void Unk7F06E690(TINT a_iValue) __asm__("fn_7F06E690");
    void Unk7F06E780() __asm__("fn_7F06E780");
    static TUnk7F06F36C Unk7F06F36C(ANTWorldGameState *a_pState,
                                        const TInputInterface::InputEvent *a_pEvent,
                                        TINT a_iDoodad) __asm__("fn_7F06F36C");

    TUINT8 m_aUnk5C[0x8];          // 0x5C
    TUnk7F071634 *m_pUnk64; // 0x64
    TUINT8 m_aUnk68[0x30];         // 0x68
    TINT m_iUnk98;                 // 0x98
};

#endif
