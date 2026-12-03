#ifndef GAME_TUNK7F2132F0_H
#define GAME_TUNK7F2132F0_H

#include "game/TUnk7F211480.h"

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

// vtable lbl_800A48F8 (constructor fn_7F213EE8); a picture entry.
class TUnk7F213EE8 : public TUnk7F211480 {
public:
    virtual void Render() __asm__("fn_7F214CB0");
    virtual void Unk13(TFLOAT a_fUnk) __asm__("fn_7F214D18");
    virtual void SetEnabled(TBOOL a_bEnabled) __asm__("fn_7F214C90");
    virtual TFLOAT Unk17() __asm__("fn_7F214CD0");
    virtual TFLOAT Unk18() __asm__("fn_7F214CD8");

    TUINT8 m_aUnk64[0x8C - 0x64];
    TFLOAT m_fUnk8C; // 0x8C
};

// vtable lbl_800A4A50 (constructor fn_7F215070): the text box.
class TUnk7F215070 : public TUnk7F038B90 {
public:
    virtual void SetEnabled(TBOOL a_bEnabled) __asm__("fn_7F215604");
    virtual TINT Unk16() __asm__("fn_7F215A68");

    // Sets the colour and whether it is fixed (then it is not dimmed).
    void Unk7F215634(TUINT32 a_uiColour, TINT a_iFixed) __asm__("fn_7F215634");

    TUINT8 m_aUnk58[0xA0 - 0x58];
    TUINT32 m_uiUnkA0; // 0xA0
    TUINT8 m_aUnkA4[0xD8 - 0xA4];
    TINT m_iUnkD8;     // 0xD8
};

#endif
