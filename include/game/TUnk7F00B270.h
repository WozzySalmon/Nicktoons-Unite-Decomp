#ifndef GAME_TUNK7F00B270_H
#define GAME_TUNK7F00B270_H

#include "toshi/Defines.h"
#include "toshi/TInputInterface.h"

class AFrontEndMainMenuState;
class TUnk7F20EFA4;
class TUnkGUIElement;

// The base of the front end's menu screens (code in game/Unk7F00B270.cpp;
// each screen is a source file of its own before game/AGameLoader.cpp).
// Its data comes before the virtual functions, so GCC puts the vtable
// pointer at 0x14. The virtual functions keep their slot numbers.
class TUnk7F00B270 {
public:
    // a_iNumItems: the menu's entries (no menu when 0).
    TUnk7F00B270(AFrontEndMainMenuState *a_pState, TINT a_iNumItems);

    // Builds the menu again with a_iNumItems entries.
    void Unk7F00B460(TINT a_iNumItems);
    // Hands the main menu to a_pNext and deletes this screen.
    void SwitchTo(TUnk7F00B270 *a_pNext);
    // Starts (1) or stops the front end's music.
    void Unk7F00B7E4(TINT a_iOn);

    AFrontEndMainMenuState *m_pState; // 0x0
    TUnk7F20EFA4 *m_pMenu;            // 0x4
    TINT m_iUnk08;                    // 0x8: -1 at first (slot 10 sets it)
    TUnkGUIElement *m_pElement;       // 0xC: the menu's GUI element
    TINT m_iUnk10;                    // 0x10: 2 at first (the menu's text set)

    virtual ~TUnk7F00B270();
    // Colours the menu and loads its text.
    virtual void Unk01();
    virtual void Unk02() = 0;
    // Passes the command on to the screen (its menu, normally).
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) = 0;
    virtual TBOOL Unk04();
    virtual void Unk05();
    virtual void Unk06(TFLOAT a_fDeltaTime) = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual TBOOL Unk09();
    virtual void Unk10(TINT a_iUnk);
    virtual TBOOL Unk11();
};

// The first screen of the main menu (0x20 bytes, game/Unk7F00B874.cpp):
// three entries (text 0x119, 0xFA and 0x10F); each sets m_iUnk08 to the
// step Unk06 takes next.
class TUnk7F00B874 : public TUnk7F00B270 {
public:
    TUnk7F00B874(AFrontEndMainMenuState *a_pState);
    virtual ~TUnk7F00B874();
    virtual void Unk01();
    virtual void Unk02();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk06(TFLOAT a_fDeltaTime);
    virtual void Unk07();
    virtual void Unk08();
    virtual TBOOL Unk09() { return TTRUE; }

    TINT m_iUnk18;          // 0x18
    TUnk7F00B874 *m_pSelf;  // 0x1C: the entries' callbacks get its address
};

// The other screens, until their files are written: the constructor and
// the overrides, named after the original functions (from their vtables),
// so the classes can be created.
class TUnk7F00A524 : public TUnk7F00B270 {
public:
    TUnk7F00A524(AFrontEndMainMenuState *a_pState, TINT a_iUnk) __asm__("fn_7F00A524");
    virtual void Unk01() __asm__("fn_7F00A614");
    virtual void Unk02() __asm__("fn_7F00A738");
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F00A7A8");
    virtual void Unk06(TFLOAT a_fDeltaTime) __asm__("fn_7F00A870");
    virtual void Unk07() __asm__("fn_7F00A7A4");
    virtual void Unk08() __asm__("fn_7F00A7A0");

    TUINT8 m_aUnk18[0x90 - 0x18];
};

class TUnk7F00ACE8 : public TUnk7F00B270 {
public:
    TUnk7F00ACE8(AFrontEndMainMenuState *a_pState) __asm__("fn_7F00ACE8");
    virtual void Unk01() __asm__("fn_7F00AD30");
    virtual void Unk02() __asm__("fn_7F00AE80");
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F00AF6C");
    virtual void Unk06(TFLOAT a_fDeltaTime) __asm__("fn_7F00AE84");
    virtual void Unk07() __asm__("fn_7F00AF68");
    virtual void Unk08() __asm__("fn_7F00AF64");

    TUINT8 m_aUnk18[0x30 - 0x18];
};

class TUnk7F00D59C : public TUnk7F00B270 {
public:
    TUnk7F00D59C(AFrontEndMainMenuState *a_pState, TINT a_iUnk) __asm__("fn_7F00D59C");
    virtual void Unk01() __asm__("fn_7F00D610");
    virtual void Unk02() __asm__("fn_7F00D750");
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F00D754");
    virtual void Unk06(TFLOAT a_fDeltaTime) __asm__("fn_7F00D93C");
    virtual void Unk07() __asm__("fn_7F00DC90");
    virtual void Unk08() __asm__("fn_7F00DCC0");
    virtual void Unk10(TINT a_iUnk) __asm__("fn_7F00D860");

    TUINT8 m_aUnk18[0x2C - 0x18];
};

#endif
