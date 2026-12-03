#ifndef GAME_TUNK7F20E4B0_H
#define GAME_TUNK7F20E4B0_H

#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F2AE940.h"

// A text element (0x11C bytes, constructor fn_7F20E4B0, code in
// game/Unk7F202744.cpp): a colour and alpha animation (TUnk7F20DA24) that
// passes everything to its text, a TUnk7F2AE940 at 0xB8.
class TUnk7F20E4B0 : public TUnk7F20DA24 {
public:
    TUnk7F20E4B0() __asm__("fn_7F20E4B0");
    virtual ~TUnk7F20E4B0();
    virtual void Render() __asm__("fn_7F20E58C");
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) __asm__("fn_7F20E5C8");
    virtual void Unk11(TUINT32 a_uiColour) __asm__("fn_7F20E5EC");
    virtual TUINT32 Unk12() __asm__("fn_7F20E618");
    virtual void Unk15(TFLOAT a_fAlpha) __asm__("fn_7F20E620");
    virtual TFLOAT Unk16() __asm__("fn_7F20E644");

    // Sets the font, the text and the scale.
    void Unk7F20E544(TINT a_iFont, const TWCHAR *a_wszText, TFLOAT a_fScale) __asm__("fn_7F20E544");

    TINT m_iFont;          // 0xB4
    TUnk7F2AE940 m_oText;  // 0xB8
};

#endif
