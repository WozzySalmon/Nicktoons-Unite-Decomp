#ifndef GAME_TUNK7F2132F0_H
#define GAME_TUNK7F2132F0_H

#include "game/TUnk7F211480.h"
#include "game/TUnk7F2AE940.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk7F21171C.h"

class TUnk7F2AE5C0;

// A frame of three pieces (0xDC bytes, constructor fn_7F037D6C).
class TUnk7F037D6C : public TUnkGUIElement {
public:
    TUnk7F037D6C(TINT a_iPieces, TFLOAT a_fUnk) __asm__("fn_7F037D6C");
    void Unk7F037E50(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F037E50");
    // Sets piece a_iIndex from a material.
    void Unk7F037E74(TINT a_iIndex, void *a_pEntry) __asm__("fn_7F037E74");
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13(TFLOAT a_fUnk);

    TUINT8 m_aUnk4C[0xDC - 0x4C];
};

// Three menu entries whose small functions are written (code in
// game/Unk7F202744.cpp); only the members those functions use are declared.

// vtable lbl_800A4700 (constructor fn_7F2132F0).
class TUnk7F2132F0 : public TUnk7F038B90 {
public:
    virtual void Render() __asm__("fn_7F213C94");
    virtual TINT Unk14(const TUINT32 *a_puiFlags) __asm__("fn_7F213D58");
    virtual TFLOAT Unk17() __asm__("fn_7F213CB4");
    virtual TFLOAT Unk18() __asm__("fn_7F213CBC");

    TUINT8 m_aUnk58[0x6C - 0x58];
    TFLOAT m_fUnk6C; // 0x6C
};

// vtable lbl_800A47B0 (constructor fn_7F211DF8); a picture entry.
class TUnk7F211DF8 : public TUnk7F211480 {
public:
    TUnk7F211DF8() __asm__("fn_7F211D54");
    // Sets the entry up from a save slot's record.
    void Unk7F2121AC(const struct TUnk7F1D7E78 *a_pRecord) __asm__("fn_7F2121AC");
    virtual void Render() __asm__("fn_7F212DEC");
    virtual TINT Unk14(const TUINT32 *a_puiFlags) __asm__("fn_7F212F2C");
    virtual TFLOAT Unk17() __asm__("fn_7F212E0C");
    virtual TFLOAT Unk18() __asm__("fn_7F212E14");

    TUINT8 m_aUnk64[0x8C - 0x64];
    TFLOAT m_fUnk8C; // 0x8C
    TFLOAT m_fUnk90; // 0x90
    TUINT8 m_aUnk94[0xBC - 0x94];
};

// The slider entry (0x138 bytes, vtable lbl_800A48F8, destructor
// fn_7F213EE8, constructor fn_7F213E64; TUnk7F20F76C in TUnk7F20EFA4.h is the
// same object): a label, a knob on a track, and the value as a percentage.
class TUnk7F213EE8 : public TUnk7F211480 {
public:
    TUnk7F213EE8() __asm__("fn_7F213E64");
    virtual ~TUnk7F213EE8();
    virtual void Render() __asm__("fn_7F214CB0");
    virtual void Unk11() __asm__("fn_7F214B64");
    virtual void Unk12() __asm__("fn_7F214C08");
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) __asm__("fn_7F214CE0");
    virtual void Unk13(TFLOAT a_fUnk) __asm__("fn_7F214D18");
    virtual TINT Unk14(const TUINT32 *a_puiFlags) __asm__("fn_7F214D38");
    virtual void SetEnabled(TBOOL a_bEnabled) __asm__("fn_7F214C90");
    virtual TFLOAT Unk17() __asm__("fn_7F214CD0");
    virtual TFLOAT Unk18() __asm__("fn_7F214CD8");

    // Moves the value one step down (0) or up (1).
    void Unk7F214DA4(TINT a_iDirection) __asm__("fn_7F214DA4");
    // Puts the knob where a_fValue (0 to 1) is.
    void Unk7F214E84(TFLOAT a_fValue) __asm__("fn_7F214E84");
    // Sets the value (0 to 1).
    void Unk7F214EC4(TFLOAT a_fValue) __asm__("fn_7F214EC4");
    // Writes the value as a percentage into the value text.
    void Unk7F214F24() __asm__("fn_7F214F24");

    TUnkGUIElement *m_pUnk64;  // 0x64
    TUnkGUIElement *m_pUnk68;  // 0x68
    TUnkGUIElement *m_pUnk6C;  // 0x6C
    TUnk7F21171C *m_pUnk70;    // 0x70: the label
    TUnk7F21171C *m_pUnk74;    // 0x74: the value text
    TUnkGUIElement *m_pUnk78;  // 0x78
    TUnk7F204B5CData *m_pUnk7C; // 0x7C: the knob
    TUnkGUIElement *m_pUnk80;  // 0x80
    TUnkGUIElement *m_pUnk84;  // 0x84
    TUnkGUIElement *m_pUnk88;  // 0x88
    TFLOAT m_fUnk8C; // 0x8C
    TINT m_iUnk90;             // 0x90: selected
    TFLOAT m_fUnk94;           // 0x94: the track's length
    TFLOAT m_fUnk98;           // 0x98
    TFLOAT m_fUnk9C;           // 0x9C: the knob's left end
    TFLOAT m_fUnkA0;           // 0xA0: its right end
    TFLOAT m_fValue;           // 0xA4
    TUnk801956C0 *m_pFont;     // 0xA8
    TINT m_iUnkAC;             // 0xAC: the knob's colour when selected
    TINT m_iUnkB0;             // 0xB0: and when not
    void *m_pUnkB4;            // 0xB4
    TWCHAR m_wszValue[0x40];   // 0xB8
};

// The menu's text box (0xEC bytes, constructor fn_7F214FF0, destructor
// fn_7F215070; vtable lbl_800A4A50): a text over a frame of three pieces and
// two knob pictures.
class TUnk7F214FF0 : public TUnk7F038B90 {
public:
    TUnk7F214FF0() __asm__("fn_7F214FF0");
    virtual ~TUnk7F214FF0();
    virtual void Render() __asm__("fn_7F215648");
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) __asm__("fn_7F215884");
    virtual void Unk11() __asm__("fn_7F215464");
    virtual void Unk12() __asm__("fn_7F215554");
    virtual void Unk13(TFLOAT a_fUnk) __asm__("fn_7F215A10");
    virtual void SetEnabled(TBOOL a_bEnabled) __asm__("fn_7F215604");
    virtual TINT Unk16() __asm__("fn_7F215A68");
    virtual TFLOAT Unk17() __asm__("fn_7F2157EC");
    virtual TFLOAT Unk18() __asm__("fn_7F215838");
    virtual void Unk19(TFLOAT a_fWidth) __asm__("fn_7F21594C");

    // Sets the font and the text, and builds the frame and knobs.
    void SetText(TUnk801956C0 *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth, TFLOAT a_fMargin,
                 TFLOAT a_fScale, TFLOAT a_fScaleSelected) __asm__("fn_7F21515C");
    // Sets the colour and whether it is fixed (then it is not dimmed).
    void Unk7F215634(TUINT32 a_uiColour, TINT a_iFixed) __asm__("fn_7F215634");

    TUnk801956C0 *m_pFont;            // 0x58
    TUnk7F2AE5C0 *m_apKnob[2];        // 0x5C
    TUnk7F2AE940 m_oText;             // 0x64
    TUnk7F037D6C *m_pFrame;           // 0xC8
    TINT m_iUnkCC;                    // 0xCC: selected
    TFLOAT m_fUnkD0;                  // 0xD0
    TWCHAR *m_pwszCopy;               // 0xD4
    TINT m_iUnkD8;                    // 0xD8: the colour is fixed
    TFLOAT m_fUnkDC;                  // 0xDC
    TFLOAT m_fUnkE0;                  // 0xE0
    TFLOAT m_fUnkE4;                  // 0xE4
    TINT m_iUnkE8;                    // 0xE8
};

#endif
