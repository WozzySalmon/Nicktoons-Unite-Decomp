#ifndef GAME_TUNK7F20E4B0_H
#define GAME_TUNK7F20E4B0_H

#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F2AE940.h"

// A text element (0x11C bytes, constructor fn_7F20E4B0, code in
// game/TUnk7F20E4B0.cpp): a colour and alpha animation (TUnk7F20DA24) that
// passes everything to its text, a TUnk7F2AE940 at 0xB8.
class TUnk7F20E4B0 : public TUnk7F20DA24 {
public:
    TUnk7F20E4B0();
    virtual ~TUnk7F20E4B0();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Unk11(TUINT32 a_uiColour);
    virtual TUINT32 Unk12();
    virtual void Unk15(TFLOAT a_fAlpha);
    virtual TFLOAT Unk16();

    // Sets the font, the text and the scale.
    void Unk7F20E544(TINT a_iFont, const TWCHAR *a_wszText, TFLOAT a_fScale);

    TUnk7F2AE940 *GetText() TSTRIPPED;

    TINT m_iFont;          // 0xB4
    TUnk7F2AE940 m_oText;  // 0xB8
};

inline TUnk7F2AE940 *TUnk7F20E4B0::GetText()
{
    return &m_oText;
}

#endif
