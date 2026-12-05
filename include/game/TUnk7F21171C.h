#ifndef GAME_TUNK7F21171C_H
#define GAME_TUNK7F21171C_H

#include "game/TUnkGUIElement.h"
#include "game/TUnk7F2AE940.h"

// A menu entry with a text (0xF0 bytes, constructor fn_7F21171C, code in
// game/Unk7F202744.cpp; vtable lbl_800A4588): the text is a TUnk7F2AE940 at
// 0x58, its style (font, sizes, colours) is at 0xC4.
class TUnk7F21171C : public TUnk7F038B90 {
public:
    TUnk7F21171C() __asm__("fn_7F21171C");
    virtual ~TUnk7F21171C();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F211BA8");
    virtual void Unk11() __asm__("fn_7F2119B4");
    virtual void Unk12() __asm__("fn_7F211A14");
    virtual void Unk13(TFLOAT a_fUnk);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TINT Unk16();
    virtual TFLOAT Unk17();
    virtual TFLOAT Unk18();

    // Sets the text and keeps a copy of it.
    void SetText(const TWCHAR *a_wszText);
    void Unk7F211A80(TINT a_iUnk);

    TUnk7F2AE940 m_oText;    // 0x58
    TINT m_iUnkBC;           // 0xBC
    TINT m_iUnkC0;           // 0xC0
    void *m_pFont;           // 0xC4
    TWCHAR *m_pwszCopy;      // 0xC8: the copy of the text
    TFLOAT m_fUnkCC;         // 0xCC
    TFLOAT m_fUnkD0;         // 0xD0
    TFLOAT m_fUnkD4;         // 0xD4: the text's scale
    TUINT32 m_uiUnkD8;       // 0xD8: colours
    TUINT32 m_uiUnkDC;       // 0xDC
    TUINT32 m_uiUnkE0;       // 0xE0
    TUINT32 m_uiUnkE4;       // 0xE4
    TFLOAT m_fUnkE8;         // 0xE8
    TINT m_iUnkEC;           // 0xEC
};

#endif
