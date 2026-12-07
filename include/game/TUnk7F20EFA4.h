#ifndef GAME_TUNK7F20EFA4_H
#define GAME_TUNK7F20EFA4_H

#include "toshi/TInputInterface.h"
#include "toshi/TColor.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk7F211480.h"
#include "game/TUnk7F21171C.h"
#include "game/TUnk801956C0.h"
#include "game/TLevelEntry.h"
#include "game/TUnk7F2AE940.h"
#include "game/TUnk7F21A4EC.h"
#include "toshi/TString16.h"
#include "toshi/T2Vector.h"

// The front end's menu (TUnk7F20EFA4), its entries and the records they are
// built from, with the functions that fill them. Split from
// game/AGoddardSlotSelect.h: the record constructors' L"" is in the .rodata
// of every unit that includes this, and the slot-select class's "" only in
// the units that include that (game/Unk7F00E174.cpp has the first only).

class PPropertyValue;
class TUnk7F2AECAC;

// One line of a text record: the input command whose button it shows, the
// line's locale string and its scale.
struct TUnk7F2103A4Line {
    TINT m_iCommand;  // 0x0
    TINT m_iStringId; // 0x4
    TFLOAT m_fScale;  // 0x8
};

// The 0x40-byte text record (up to five lines) that Unk7F2039CC fills for
// fn_7F2103A4 and TUnk7F2034D0 (callers copy it whole).
struct TUnk7F2103A4 : public T2Vector<TUnk7F2103A4Line, 5> {
};

// Adds the lines of text record a_uiIndex (0 to 5, from the table
// lbl_800A31B8) to a_pText; TFALSE for another index.
TBOOL Unk7F2039CC(TUINT a_uiIndex, TUnk7F2103A4 *a_pText);

// The huddata colour block at TUnk8019565C+0x3C.
class TUnk8019565C3C {
public:
    TFLOAT m_fUnk00, m_fUnk04, m_fUnk08, m_fUnk0C;
    TFLOAT m_fUnk10, m_fUnk14, m_fUnk18, m_fUnk1C;
    TFLOAT m_fUnk20, m_fUnk24, m_fUnk28, m_fUnk2C;
    TFLOAT m_fUnk30, m_fUnk34, m_fUnk38, m_fUnk3C;
    TFLOAT m_fUnk40, m_fUnk44, m_fUnk48, m_fUnk4C;
    TFLOAT m_fUnk50, m_fUnk54, m_fUnk58, m_fUnk5C, m_fUnk60;
    TFLOAT m_fUnk64, m_fUnk68, m_fUnk6C, m_fUnk70, m_fUnk74, m_fUnk78;
    TFLOAT m_fUnk7C; // 0x7C: the save slot entry's picture's turning speed
    TFLOAT m_fUnk80;
};

class TUnk7F038698;
class TUnk7F038B90;

// One slot of the menu's entry array (12 bytes).
struct TUnk7F20EFA4Slot {
    TUnk7F20EFA4Slot() { m_pEntry = TNULL; }

    void (*m_pCallback)(void *); // 0x0
    void *m_pData;               // 0x4
    TUnk7F038B90 *m_pEntry;      // 0x8
};

// The menu built at fn_7F20EFA4 (0x74 bytes); the vtable pointer is at 0x70.
class TUnk7F2AE5C0;
class TUnk7F210220 {
public:
    TUnk7F210220(TINT a_iCapacity, TFLOAT a_fUnk20)
        : m_iCount(0), m_iCapacity(a_iCapacity), m_iUnk14(0), m_fUnk18(0.0f), m_fUnk1C(0.0f), m_fUnk20(a_fUnk20),
          m_fUnk24(0.9f), m_fUnk28(1.0f), m_pUnk30(TNULL), m_pUnk38(TNULL)
    {
    }

    TUnk7F20EFA4Slot *m_pSlots; // 0x0
    TINT m_iCount;              // 0x4: the entries added
    TINT m_iCapacity;           // 0x8
    TUnk7F038698 *m_pUnkC;      // 0xC: the highlight bar
    TUnk801956C0 *m_pFont;      // 0x10
    TINT m_iUnk14;              // 0x14
    TFLOAT m_fUnk18;            // 0x18
    TFLOAT m_fUnk1C;            // 0x1C
    TFLOAT m_fUnk20;            // 0x20
    TFLOAT m_fUnk24;            // 0x24
    TFLOAT m_fUnk28;            // 0x28
    TUnk7F2AE940 *m_pUnk2C;     // 0x2C
    TUnk7F2AE940 *m_pUnk30;     // 0x30
    TUnk7F2AE5C0 *m_pUnk34;     // 0x34
    TUnk7F21A4EC *m_pUnk38;     // 0x38: the title
    TString16 m_oUnk3C;         // 0x3C
    TString16 m_oUnk48;         // 0x48
    TUnk7F2AE940 *m_pUnk54;     // 0x54
    TUnk7F2AE5C0 *m_pUnk58;     // 0x58
    TString16 m_oUnk5C;         // 0x5C
    TUnkGUIElement *m_pUnk68;   // 0x68: the text record (TUnk7F2034D0)
    TINT m_iUnk6C;              // 0x6C
};

class TUnk7F2101F0;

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

// A menu's on/off entry (0x84 bytes, constructor fn_7F2107E0, code in
// game/Unk7F202744.cpp; vtable lbl_800A4368): a picture entry
// (TUnk7F211480) with five more elements.
class TUnk7F2107E0 : public TUnk7F211480 {
public:
    TUnk7F2107E0();
    virtual ~TUnk7F2107E0();
    virtual void Render();
    virtual void Unk11();
    virtual void Unk12();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual void Unk13(TFLOAT a_fUnk);
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual TINT Unk14(const TUINT32 *a_puiFlags);
    virtual TFLOAT Unk17();
    virtual TFLOAT Unk18();

    // Sets the entry up from a record.
    void Unk7F2109F4(const struct TUnk7F20F818 &a_rEntry) __asm__("fn_7F2109F4");
    // Sets the value (0 or 1).
    void Unk7F21130C(TINT a_iValue, TINT a_iUnk);

    TUnkGUIElement *m_pUnk64;  // 0x64
    TUnkGUIElement *m_pUnk68;  // 0x68
    TUnk7F21171C *m_pUnk6C;    // 0x6C: the title text
    TUnk7F21171C *m_pUnk70;    // 0x70: the text of the 0 value
    TUnk7F21171C *m_pUnk74;    // 0x74: the text of the 1 value
    TFLOAT m_fUnk78;           // 0x78
    TINT m_iValue;             // 0x7C
    TINT m_iUnk80;             // 0x80
};

class TUnk7F213EE8;

// What fn_7F20F76C builds a slider entry (TUnk7F213EE8, in
// game/TUnk7F2132F0.h) from (0x4C bytes; read by its Init). The
// colours are TColors: their constructors' stores go through the members'
// own addresses (TUnk7F1CBB30::Unk01 stores them relative to the stack
// pointer, not to the record).
struct TUnk7F213EE8Record {
    TUnk7F213EE8Record()
        : m_pSection00(TNULL), m_pSection04(TNULL), m_pSection08(TNULL), m_pSection0C(TNULL), m_pSection10(TNULL),
          m_fUnk14(0.0f), m_oUnk18(0xFF00FF), m_oUnk1C(0xFFFF00FF), m_oUnk20(0xFFFFFF), m_oUnk24(0xFFFFFFFF),
          m_oUnk28(0x7F00FF), m_fUnk2C(0.0f), m_fUnk30(0.0f), m_fUnk34(0.0f), m_fUnk38(0.0f),
          m_wszLabel((const TWCHAR *)L""), m_pFont(TUnk801956C0::ms_pUnk801956C4), m_fUnk44(1.0f), m_fScale(1.2f)
    {
    }

    TUnk7F2AECAC *m_pSection00; // 0x00: the bar
    TUnk7F2AECAC *m_pSection04; // 0x04
    TUnk7F2AECAC *m_pSection08; // 0x08: the track's pictures
    TUnk7F2AECAC *m_pSection0C; // 0x0C
    TUnk7F2AECAC *m_pSection10; // 0x10
    TFLOAT m_fUnk14;            // 0x14: the slider's 0x8C
    TColor m_oUnk18;            // 0x18
    TColor m_oUnk1C;            // 0x1C: the knob's when not selected
    TColor m_oUnk20;            // 0x20
    TColor m_oUnk24;            // 0x24: the knob's when selected
    TColor m_oUnk28;            // 0x28: the bar's
    TFLOAT m_fUnk2C;            // 0x2C
    TFLOAT m_fUnk30;            // 0x30
    TFLOAT m_fUnk34;            // 0x34
    TFLOAT m_fUnk38;            // 0x38
    const TWCHAR *m_wszLabel;   // 0x3C
    TUnk801956C0 *m_pFont;      // 0x40
    TFLOAT m_fUnk44;            // 0x44
    TFLOAT m_fScale;            // 0x48: of the font's line height
};

class TUnk7F20EFA4 : public TUnk7F210220 {
public:
    TUnk7F20EFA4(TINT a_iUnk0, TUnkGUIElement *a_pElement, TINT a_iUnk2, TINT a_iUnk3,
                 TUINT32 a_uiColour, TINT a_iUnk5, TFLOAT a_fUnk6,
                 TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F20EFA4");
    virtual ~TUnk7F20EFA4();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F20FEFC");
    // Turns a button event into a command for ProcessCommand (slot 2).
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pEvent);

    void Unk7F20F5D0(TFLOAT a_f0, TFLOAT a_f1);
    // Adds a slider entry; choosing it calls a_pCallback(a_pData).
    TUnk7F213EE8 *Unk7F20F76C(const TUnk7F213EE8Record *a_pRecord, void (*a_pCallback)(void *), void *a_pData);
    void Unk7F2102B8(TINT a_bOn);
    void Unk7F21038C(TFLOAT a_fUnk);
    // The command a button event stands for.
    static TINT Unk7F2100B8(const TInputInterface::InputEvent *a_pEvent);
    // Adds an on/off entry; choosing it calls a_pCallback(a_pData).
    TUnk7F2107E0 *Unk7F20F818(const TUnk7F20F818 &a_rEntry, void (*a_pCallback)(void *), void *a_pData);
    // Adds an entry (a text box, TUnk7F214FF0) showing a_wszText; choosing
    // it calls a_pCallback(a_pData). a_pFont TNULL: the menu's own.
    TUnk7F038B90 *Unk7F20F5DC(const TWCHAR *a_wszText, void (*a_pCallback)(void *), void *a_pData,
                              TUnk801956C0 *a_pFont, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F20F5DC");
    // The question dialog calls it (0, -1, 1) after adding its text.
    void Unk7F210164(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2);
    TINT Unk7F20FE48(TFLOAT a_fDeltaTime);
    void Unk7F210220(TINT a_bOn);
    TUnk7F2101F0 *Unk7F2101F0(TINT a_iIndex);
    void Unk7F2102EC(const TWCHAR *a_wszText);
    void Unk7F2103A4(const TUnk7F2103A4 *a_pData) __asm__("fn_7F2103A4");
    // Shows a subtitle (a text on a picture) below the title.
    void Unk7F210674(const TWCHAR *a_wszText, TUINT32 a_uiColour, TFLOAT a_fScale);
    void Unk7F2104F4(const TWCHAR *a_wszText, TUINT32 a_uiColour);
    void Unk7F20F970(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4);
    // Adds a save slot's entry; choosing it calls a_pCallback(a_pData).
    class TUnk7F211DF8 *Unk7F20F8C4(const struct TUnk7F1D7E78 *a_pRecord, void (*a_pCallback)(void *), void *a_pData);
};

// The menu's highlight-bar object (fn_7F038698), a GUI element: the
// movies screen scales it through its transform at 0xC.
class TUnk7F038698 : public TUnk7F21A4EC {
public:
    TUnk7F038698(TUINT32 a_uiColour, TINT a_iUnk);
    virtual ~TUnk7F038698();

    // Ticks the entries and gives the selected one the buttons pressed
    // (a_piButtons: the bits, then the pointer's position as two floats);
    // returns what the entry did with them (0: nothing). Bit 0x40 selects
    // the entry under the pointer, bits 1 and 2 move to the next or the
    // previous enabled entry.
    TINT Unk7F0388EC(TFLOAT a_fDeltaTime, TINT *a_piButtons);
    // Adds an entry at the end of the ring.
    void Unk7F038730(TUnk7F038B90 *a_pEntry);
    // Stacks the entries downwards from a_fTop (each takes its height and
    // its Unk17/Unk18 margins), sizes the bar to them (its width a_fWidth
    // unless that is -1; its height the stack plus a_fUnk and a_fTop) and
    // selects the first.
    void Unk7F038784(TFLOAT a_fUnk, TFLOAT a_fTop, TFLOAT a_fWidth);
    // Selects an entry (TNULL: none).
    void Unk7F038AAC(TUnk7F038B90 *a_pEntry);
    // The selected entry's number (-1: none).
    TINT Unk7F038B4C();
    void Unk7F21A84C(TINT a_bOn) __asm__("SetShown__12TUnk7F21A4ECi");
    void Unk7F21B3A4(TFLOAT a_fUnk) __asm__("Unk7F21B3A4__12TUnk7F21A4EC");
    void Unk7F21B3D0(TFLOAT a_fUnk) __asm__("Unk7F21B3D0__12TUnk7F21A4EC");

    TUnk7F038B90 *m_pUnkB4; // 0xB4: the first entry
    TUnk7F038B90 *m_pUnkB8; // 0xB8: the selected entry
    TINT m_iUnkBC;          // 0xBC: 1: the selected entry is moved to the top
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

// Writes text a_iText into a_wszOut (a_iSize characters), formatted with a_rValue.
void Unk7F0124B0(TWCHAR *a_wszOut, TINT a_iSize, TINT a_iText, const PPropertyValue &a_rValue) __asm__("fn_7F0124B0");
// Copies text a_iText into a_wszOut (a_iSize characters).
void Unk7F012460(TWCHAR *a_wszOut, TINT a_iSize, TINT a_iText) __asm__("fn_7F012460");
// A level's name text and icon material name (game/Unk7F00E674.cpp).
TINT Unk7F00F0B8(TINT a_iLevel);
const TCHAR *Unk7F00F0F0(TINT a_iLevel);
TUnk7F2AECAC *Unk7F2AECAC(const TCHAR *a_szName) __asm__("GetTextureSection__26T2GUITextureSectionManagerPCc");

#endif
