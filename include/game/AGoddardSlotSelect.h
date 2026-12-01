#ifndef GAME_AGODDARDSLOTSELECT_H
#define GAME_AGODDARDSLOTSELECT_H

#include "game/ANTGameState.h"
#include "game/AGoddardSaveState.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk801956C0.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk80196100.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F0124B0.h"
#include "game/TUnk8019565C.h"
#include "game/AApplication.h"
#include "game/TUnk7F20F8C4.h"

class PPropertyValue;
class TUnk7F2AECAC;
class TUnk7F00F70C;

class TUnk7F0147DC;
class TUnk7F240314;

// The huddata colour block at TUnk8019565C+0x3C.
class TUnk8019565C3C {
public:
    TFLOAT m_fUnk00, m_fUnk04, m_fUnk08, m_fUnk0C;
    TFLOAT m_fUnk10, m_fUnk14, m_fUnk18, m_fUnk1C;
    TFLOAT m_fUnk20, m_fUnk24, m_fUnk28, m_fUnk2C;
    TFLOAT m_fUnk30, m_fUnk34, m_fUnk38, m_fUnk3C;
    TFLOAT m_fUnk40, m_fUnk44, m_fUnk48, m_fUnk4C;
    TFLOAT m_fUnk50, m_fUnk54, m_fUnk58, m_fUnk5C, m_fUnk60;
    TUINT8 m_aUnk64[0x1C];
    TFLOAT m_fUnk80;
};

// The callback record written by fn_7F1D8838 and passed to fn_7F20F8C4.
class TUnk7F1D8838Data {
public:
    class AGoddardSlotSelect *m_pOwner; // 0x0
    TINT m_iIndex;                      // 0x4
};

class TUnk7F038698;

// The menu built at fn_7F20EFA4; the vtable pointer is at 0x70.
class TUnk7F21B390;
class TUnk7F210220 {
public:
    TUINT8 m_aUnk00[0xC];
    TUnk7F038698 *m_pUnkC; // 0xC
    TUINT8 m_aUnk10[0x2C - 0x10];
    TUnkGUIElement *m_pUnk2C; // 0x2C: its colour (0x3C) is the highlight bar's
    TUINT8 m_aUnk30[0x38 - 0x30];
    TUnk7F21B390 *m_pUnk38;   // 0x38: the title
    TUINT8 m_aUnk3C[0x6C - 0x3C];
    TINT m_iUnk6C;            // 0x6C
};

// The menu's title (TUnk7F210220+0x38).
class TUnk7F21B390 {
public:
    void SetColour(TUINT32 a_uiColour) __asm__("fn_7F21B390");
};

class TUnk7F2101F0;

// The 0x40-byte record filled by fn_7F2039CC for fn_7F2103A4 (both
// callers copy 0x40 bytes).
struct TUnk7F2103A4 {
    TINT m_iUnk00;
    TUINT8 m_aUnk04[0x3C];
};

// What fn_7F20F818 builds a menu's on/off entry from (0x30 bytes). The
// empty texts are a 4-byte L"" in the original's .rodata (GCC's wchar_t),
// first in the string pool of the unit that builds one.
struct TUnk7F20F818 {
    TUnk7F20F818()
    {
        m_pFont = TNULL;
        m_pMaterial = TNULL;
        m_wszTitle = (const TWCHAR *)L"";
        m_wszOn = (const TWCHAR *)L"";
        m_wszOff = (const TWCHAR *)L"";
        m_fUnk18 = 1.0f;
        m_fUnk1C = 1.25f;
        m_fUnk20 = 0.0f;
        m_fUnk24 = 0.0f;
        m_fUnk28 = 0.0f;
        m_iUnk2C = 0;
    }

    TUnk801956C0 *m_pFont;     // 0x0
    TUnk7F2AECAC *m_pMaterial; // 0x4
    TUINT32 m_uiColour;        // 0x8
    const TWCHAR *m_wszTitle;  // 0xC
    const TWCHAR *m_wszOn;     // 0x10
    const TWCHAR *m_wszOff;    // 0x14
    TFLOAT m_fUnk18;           // 0x18
    TFLOAT m_fUnk1C;           // 0x1C
    TFLOAT m_fUnk20;           // 0x20
    TFLOAT m_fUnk24;           // 0x24
    TFLOAT m_fUnk28;           // 0x28
    TINT m_iUnk2C;             // 0x2C
};

// A menu's on/off entry (0x84 bytes, constructor fn_7F2107E0).
class TUnk7F2107E0 {
public:
    // Sets the value (0 or 1).
    void Unk7F21130C(TINT a_iValue, TINT a_iUnk) __asm__("fn_7F21130C");

    TUINT8 m_aUnk00[0x7C];
    TINT m_iValue; // 0x7C
};

class TUnk7F20EFA4 : public TUnk7F210220 {
public:
    TUnk7F20EFA4(TINT a_iUnk0, TUnkGUIElement *a_pElement, TINT a_iUnk2, TINT a_iUnk3,
                 TUINT8 a_uiUnk4, TINT a_iUnk5, TFLOAT a_fUnk6,
                 TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F20EFA4");
    virtual ~TUnk7F20EFA4();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F20FEFC");
    // TTRUE while the menu is still moving (slot 2, fn_7F210048).
    virtual TBOOL Unk2() __asm__("fn_7F210048");

    void Unk7F20F5D0(TFLOAT a_f0, TFLOAT a_f1) __asm__("fn_7F20F5D0");
    // Adds an on/off entry; choosing it calls a_pCallback(a_pData).
    TUnk7F2107E0 *Unk7F20F818(const TUnk7F20F818 &a_rEntry, void (*a_pCallback)(void *), void *a_pData) __asm__("fn_7F20F818");
    // Adds an entry (a text box, TUnk7F214FF0) showing a_wszText; choosing
    // it calls a_pCallback(a_pData). a_iFont 0: the menu's own.
    TUnk7F038B90 *Unk7F20F5DC(const TWCHAR *a_wszText, void (*a_pCallback)(void *), void *a_pData,
                              TINT a_iFont, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F20F5DC");
    TINT Unk7F20FE48(TFLOAT a_fDeltaTime) __asm__("fn_7F20FE48");
    void Unk7F210220(TINT a_bOn) __asm__("fn_7F210220");
    TUnk7F2101F0 *Unk7F2101F0(TINT a_iIndex) __asm__("fn_7F2101F0");
    void Unk7F2102EC(const TWCHAR *a_wszText) __asm__("fn_7F2102EC");
    void Unk7F2103A4(const TUnk7F2103A4 *a_pData) __asm__("fn_7F2103A4");
    void Unk7F2104F4(const TWCHAR *a_wszText, TUINT32 a_uiColour) __asm__("fn_7F2104F4");
    void Unk7F20F970(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F20F970");
    // Adds a save slot's entry; choosing it calls a_pCallback(a_pData).
    void Unk7F20F8C4(const struct TUnk7F1D7E78 *a_pRecord, void (*a_pCallback)(void *), void *a_pData) __asm__("fn_7F20F8C4");
};

// The menu's highlight-bar object (fn_7F038698), a GUI element: the
// movies screen scales it through its transform at 0xC.
class TUnk7F038698 : public TUnkGUIElement {
public:
    void Unk7F21A84C(TINT a_bOn) __asm__("fn_7F21A84C");

    TUINT8 m_aUnk4C[0xBC - 0x4C];
    TINT m_iUnkBC; // 0xBC
};

// The 0x68-byte record a save slot's menu entry is built from
// (fn_7F20F8C4). The empty texts are the 4-byte L"" (as in TUnk7F20F818).
struct TUnk7F1D7E78 {
    TUnk7F1D7E78()
    {
        m_p00 = TUnk801956C0::ms_pUnk801956C4;
        m_p04 = TUnk801956C0::ms_pUnk801956C4;
        m_p08 = TUnk801956C0::ms_pUnk801956C4;
        m_p0C = TUnk801956C0::ms_pSingleton;
        m_p10 = TNULL;
        m_p14 = TNULL;
        m_p18 = TNULL;
        m_ui1C = 0xFF0000FF;
        m_ui20 = 0xFFFFFFFF;
        m_ui24 = 0xFFFFFFFF;
        m_ui28 = 0xFF00FF;
        m_ui2C = 0xFF00FF;
        m_wsz30 = (const TWCHAR *)L"";
        m_wsz34 = (const TWCHAR *)L"";
        m_wsz38 = (const TWCHAR *)L"";
        m_wsz3C = (const TWCHAR *)L"";
        m_wsz40 = (const TWCHAR *)L"";
        m_wsz44 = (const TWCHAR *)L"";
        m_f48 = 0.0f;
        m_f4C = 0.0f;
        m_f50 = 0.0f;
        m_f58 = 0.5f;
        m_f5C = 0.9f;
        m_f60 = 1.0f;
        m_f64 = 0.0f;
    }

    TUnk801956C0 *m_p00, *m_p04, *m_p08, *m_p0C; // fonts
    TUnk7F2AECAC *m_p10, *m_p14, *m_p18;         // materials
    TUINT32 m_ui1C, m_ui20, m_ui24, m_ui28, m_ui2C;
    const TWCHAR *m_wsz30, *m_wsz34, *m_wsz38, *m_wsz3C, *m_wsz40, *m_wsz44;
    TFLOAT m_f48, m_f4C, m_f50, m_f54, m_f58, m_f5C, m_f60, m_f64;
};

// A menu entry returned by TUnk7F20EFA4::Unk7F2101F0.
class TUnk7F2101F0 : public TUnk7F038B90 {
public:
    void Unk7F212F4C(const TWCHAR *a_wszText) __asm__("fn_7F212F4C");
    void Unk7F212FF4(TINT a_iUnk) __asm__("fn_7F212FF4");
};

void Unk7F2039CC(TUINT a_uiUnk, TINT *a_pData) __asm__("fn_7F2039CC");
// Writes text a_iText into a_wszOut (a_iSize characters), formatted with a_rValue.
void Unk7F0124B0(TWCHAR *a_wszOut, TINT a_iSize, TINT a_iText, const PPropertyValue &a_rValue) __asm__("fn_7F0124B0");
// Copies text a_iText into a_wszOut (a_iSize characters).
void Unk7F012460(TWCHAR *a_wszOut, TINT a_iSize, TINT a_iText) __asm__("fn_7F012460");
// A level's name text and icon material name (game/Unk7F00E674.cpp).
TINT Unk7F00F0B8(TINT a_iLevel);
const TCHAR *Unk7F00F0F0(TINT a_iLevel);
TINT Unk7F06D4DC() __asm__("fn_7F06D4DC");
TINT Unk7F06D50C(TINT a_iIndex) __asm__("fn_7F06D50C");
TUnk7F2AECAC *Unk7F2AECAC(const TCHAR *a_szName) __asm__("fn_7F2AECAC");
typedef void (*TUnk7F1D8838CallbackFn)(TUnk7F1D8838Data *);
void Unk7F20F8C4(TUnk7F20EFA4 *a_pMenu, void *a_p0, TUnk7F1D8838CallbackFn a_pCallback, TUnk7F1D8838Data *a_pData) __asm__("fn_7F20F8C4");

// The save-slot selection state of a Goddard game (0x354 bytes). Its code is
// in src/game/AGoddardSlotSelect.cpp. The overrides take their names from
// AGameState; the others are named after their addresses.
class AGoddardSlotSelect : public ANTGameState {
    TDECLARE_CLASS();

public:
    AGoddardSlotSelect();
    virtual ~AGoddardSlotSelect();

    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnActivate();
    virtual void OnDeactivate();

    // An inline member the original linker removed: its "" is the four
    // zero bytes after "bad_alloc" in this unit's .rodata.
    const TCHAR *UnkStripped() TSTRIPPED;

    void Unk7F1D7B78(AGoddardSaveState *a_pState, TUnk7F240314 *a_pMemory);
    void Unk7F1D8740();
    void Unk7F1D8778();

    TINT m_iUnk58;                    // 0x58
    TINT m_iAnswer5C;                 // 0x5C
    TUnk7F240314 *m_pUnk60;           // 0x60
    TINT m_iSlot64;                   // 0x64
    TUINT8 m_aUnk68[0xC0];            // 0x68
    TUnk7F1D8838Data m_aCallback[3];      // 0x128
    AGoddardSaveState *m_pState140;   // 0x140
    TINT m_iStep144;                  // 0x144
    TUnk7F20EFA4 *m_pMenu148;         // 0x148
    TUnkGUIElement *m_pElement14C;    // 0x14C
    TUnk7F0124B0 m_oProp150;          // 0x150
    TUnk7F0124B0 m_oProp1D0;          // 0x1D0
    TUnk7F0124B0 m_oProp250;          // 0x250
    TUnk7F0124B0 m_oProp2D0;          // 0x2D0
    TINT m_iUnk350;                   // 0x350
};

inline const TCHAR *AGoddardSlotSelect::UnkStripped() { return ""; }

#endif
