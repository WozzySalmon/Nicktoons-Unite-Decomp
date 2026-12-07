#ifndef GAME_TUNK7F1CBB30_H
#define GAME_TUNK7F1CBB30_H

#include "game/TUnk7F1CAEC0.h"
#include "game/AGoddardSaveState.h"

// The in-game options screen (0x150 bytes, game/Unk7F1CAEC0.cpp): two
// sliders (volume), two on/off entries and a quit entry. Its vtable is
// lbl_80099180; the name is its constructor's address.
class TUnk7F1CBB30;
struct TUnk7F1CBB30Entry {
    TUnk7F1CBB30 *m_pScreen;
};

class TUnk7F1CBB30 : public TUnk7F1CAEC0 {
public:
    TUnk7F1CBB30(AInGameMainMenuState *a_pState, TINT a_iFlag) __asm__("fn_7F1CBB30");
    virtual ~TUnk7F1CBB30();
    virtual void Unk01();
    virtual void Unk02();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk08(TFLOAT a_fDeltaTime);
    virtual void Unk09();
    virtual void Unk10();

    // Callbacks of the entries (r3 is the screen, as the entry's data).
    static void Unk7F1CCFDC(TUnk7F1CBB30Entry *a_pEntry);
    TFLOAT Unk7F1CCFEC();
    TFLOAT Unk7F1CCFF8();
    void Unk7F1CD004();
    void Unk7F1CD124(TINT a_bShow);
    void Unk7F1CBAC8(TINT a_iFlag);
    void Unk7F1CD060(TINT a_iMode) __asm__("fn_7F1CD060");
    void Unk7F1CD0C8();
    // The vibration option: a_iValue 0 switches it on, 1 off (for this
    // screen's controller when 0x144 is set, else for all of them).
    void Unk7F1CD1EC(TINT a_iValue, TINT a_iUnk, TINT a_bNoTest);
    // Sets the vibration of this screen's controller.
    void Unk7F1CD294(TINT a_bOff);
    // Shows the vibration option's state.
    void Unk7F1CD3A8();

    TUnk7F1CBB30 *m_pSelf;    // 0x120
    TUnk7F20F76C *m_pUnk124;  // 0x124
    TUnk7F20F76C *m_pUnk128;  // 0x128
    TUnk7F2107E0 *m_pUnk12C;  // 0x12C
    TUnk7F2107E0 *m_pUnk130;  // 0x130
    TFLOAT m_fUnk134;         // 0x134
    TFLOAT m_fUnk138;         // 0x138
    TFLOAT m_fUnk13C;         // 0x13C
    TINT m_iUnk140;           // 0x140
    TINT m_iUnk144;           // 0x144
    TINT m_iUnk148;           // 0x148
    TINT m_iUnk14C;           // 0x14C
};

// The save/load object the options screen opens (0xB0 bytes, vtable
// lbl_80099050).
class TUnk7F1CBA30 : public SaveLoadSKU {
public:
    TUnk7F1CBA30(TUnk7F1CBB30 *a_pScreen) __asm__("fn_7F1CBA30");
    virtual ~TUnk7F1CBA30();
    virtual void OnRemoval();

    TUnk7F1CBB30 *m_pScreen; // 0xAC
};

// The in-game menu's second screen (0x1BC bytes, vtable lbl_80099278;
// named after its constructor, fn_7F1CD46C).
class TUnk7F1CD46C : public TUnk7F1CAEC0 {
public:
    TUnk7F1CD46C(AInGameMainMenuState *a_pState, TINT a_iFlag) __asm__("fn_7F1CD46C");
    virtual ~TUnk7F1CD46C();
    virtual void Unk01();
    virtual void Unk02();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk08(TFLOAT a_fDeltaTime);
    virtual void Unk09();
    virtual void Unk10();
    virtual TBOOL Unk12();

    // Callbacks (the screen is the entry's data).
    static void Unk7F1CDE1C(TUnk7F1CBB30Entry *a_pEntry);
    static void Unk7F1CDE2C(TUnk7F1CBB30Entry *a_pEntry);

    TUnk7F1CD46C *m_pSelf;       // 0x120
    TINT m_iUnk124;              // 0x124
    TUnkGUIElement *m_pUnk128;   // 0x128
    TFLOAT m_fUnk12C;            // 0x12C
    TINT m_iUnk130;              // 0x130
    TUINT8 m_aUnk134[0x1B4 - 0x134];
    TINT m_iUnk1B4;              // 0x1B4
    TINT m_iUnk1B8;              // 0x1B8
};

// The in-game menu's third screen (vtable lbl_80099358; named after its
// constructor, fn_7F1CDE44).
class TUnk7F1CDE44 : public TUnk7F1CAEC0 {
public:
    TUnk7F1CDE44(AInGameMainMenuState *a_pState) __asm__("fn_7F1CDE44");
    virtual ~TUnk7F1CDE44();
    virtual void Unk01();
    virtual void Unk02();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk05(const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk08(TFLOAT a_fDeltaTime);
    virtual void Unk09();
    virtual void Unk10();

    static void Unk7F1CE474(TUnk7F1CBB30Entry *a_pEntry);
    static void Unk7F1CE484(TUnk7F1CBB30Entry *a_pEntry);
    static void Unk7F1CE494(TUnk7F1CBB30Entry *a_pEntry);

    TUnk7F1CDE44 *m_pSelf;       // 0x120
    TUnkGUIElement *m_pUnk124;   // 0x124
};

#endif
