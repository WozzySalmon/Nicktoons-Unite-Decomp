#ifndef GAME_TUNK7F00B270_H
#define GAME_TUNK7F00B270_H

#include "toshi/Defines.h"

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
    virtual TBOOL Unk03() = 0;
    virtual TBOOL Unk04();
    virtual void Unk05();
    virtual void Unk06(TFLOAT a_fDeltaTime) = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual TBOOL Unk09();
    virtual void Unk10(TINT a_iUnk);
    virtual TBOOL Unk11();
};

// Two of the screens, until their files are written: the constructor
// AFrontEndMainMenuState calls, and the base's pure slots (named after the
// original functions, so the classes can be created).
class TUnk7F00A524 : public TUnk7F00B270 {
public:
    TUnk7F00A524(AFrontEndMainMenuState *a_pState, TINT a_iUnk) __asm__("fn_7F00A524");
    virtual void Unk02() __asm__("fn_7F00A614");
    virtual TBOOL Unk03() __asm__("fn_7F00A738");
    virtual void Unk06(TFLOAT a_fDeltaTime) __asm__("fn_7F00A870");
    virtual void Unk07() __asm__("fn_7F00A7A4");
    virtual void Unk08() __asm__("fn_7F00A7A0");
    TUINT8 m_aUnk18[0x90 - 0x18];
};

class TUnk7F00B874 : public TUnk7F00B270 {
public:
    TUnk7F00B874(AFrontEndMainMenuState *a_pState) __asm__("fn_7F00B874");
    virtual void Unk02() __asm__("fn_7F00B8C0");
    virtual TBOOL Unk03() __asm__("fn_7F00BA40");
    virtual void Unk06(TFLOAT a_fDeltaTime) __asm__("fn_7F00BA7C");
    virtual void Unk07() __asm__("fn_7F00BBB4");
    virtual void Unk08() __asm__("fn_7F00BBE4");
    TUINT8 m_aUnk18[0x20 - 0x18];
};

#endif
