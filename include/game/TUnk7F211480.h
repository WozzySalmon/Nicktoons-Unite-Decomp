#ifndef GAME_TUNK7F211480_H
#define GAME_TUNK7F211480_H

#include "game/TUnkGUIElement.h"

class TUnk7F2AE5C0;

// A colour from red, green, blue and alpha (0 to 1).
inline TUINT32 Unk7F211480Colour(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB, TFLOAT a_fA)
{
    return (TINT)(a_fR * 255.0f) << 24 | (TINT)(a_fG * 255.0f) << 16 | (TINT)(a_fB * 255.0f) << 8 | (TINT)(a_fA * 255.0f);
}

// What fn_7F211560 builds a picture entry from (0x14 bytes). The default
// colour is built with the colour helper (opaque black, 0xFF): it names
// 1.0 and 255.0 in the constant pool, and fn_7F2109F4 keeps that 255.0 load
// for its own colours.
struct TUnk7F211560Record {
    TUnk7F211560Record()
    {
        m_pMaterial = TNULL;
        m_fWidth = 0.0f;
        m_fHeight = 0.0f;
        m_fUnkC = 0.0f;
        m_uiColour = Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f);
    }

    void *m_pMaterial;   // 0x0
    TFLOAT m_fWidth;     // 0x4
    TFLOAT m_fHeight;    // 0x8
    TFLOAT m_fUnkC;      // 0xC
    TUINT32 m_uiColour;  // 0x10
};

// A menu entry with a picture (0x64 bytes, constructor fn_7F211480, code in
// game/Unk7F202744.cpp; vtable lbl_800A4468). The on/off entry
// TUnk7F2107E0 derives from it.
class TUnk7F211480 : public TUnk7F038B90 {
public:
    TUnk7F211480();
    virtual ~TUnk7F211480();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    // Puts the picture in the entry, and takes it out (Unk12).
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13(TFLOAT a_fUnk);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TINT Unk16();
    virtual TFLOAT Unk17();
    virtual TFLOAT Unk18();

    void Unk7F211560(const TUnk7F211560Record *a_pRecord);

    TUnk7F2AE5C0 *m_pPicture; // 0x58
    TINT m_iUnk5C;            // 0x5C
    TFLOAT m_fUnk60;          // 0x60
};

#endif
