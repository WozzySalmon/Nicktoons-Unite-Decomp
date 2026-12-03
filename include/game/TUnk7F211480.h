#ifndef GAME_TUNK7F211480_H
#define GAME_TUNK7F211480_H

#include "game/TUnkGUIElement.h"

class TUnk7F2AE5C0;

// What fn_7F211560 builds a picture entry from (0x14 bytes).
struct TUnk7F211560Record {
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
    TUnk7F211480() __asm__("fn_7F211480");
    virtual ~TUnk7F211480();
    virtual void Render() __asm__("fn_7F21168C");
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) __asm__("fn_7F2116BC");
    // Puts the picture in the entry, and takes it out (Unk12).
    virtual void Unk11() __asm__("fn_7F2115F4");
    virtual void Unk12() __asm__("fn_7F211644");
    virtual void Unk13(TFLOAT a_fUnk) __asm__("fn_7F2116F4");
    virtual void SetEnabled(TBOOL a_bEnabled) __asm__("fn_7F211684");
    virtual TINT Unk16() __asm__("fn_7F211714");
    virtual TFLOAT Unk17() __asm__("fn_7F2116AC");
    virtual TFLOAT Unk18() __asm__("fn_7F2116B4");

    void Unk7F211560(const TUnk7F211560Record *a_pRecord) __asm__("fn_7F211560");

    TUnk7F2AE5C0 *m_pPicture; // 0x58
    TINT m_iUnk5C;            // 0x5C
    TFLOAT m_fUnk60;          // 0x60
};

#endif
