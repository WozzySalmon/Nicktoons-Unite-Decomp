#ifndef GAME_TUNK7F20A894_H
#define GAME_TUNK7F20A894_H

#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"

// A HUD counter (0x118 bytes, constructor fn_7F20A894, code in
// game/Unk7F202744.cpp; vtable lbl_800A3890): a number in a text element
// (0xB8) over a picture (0xBC) with a holder (0xC0). ACamera.h has an
// older partial declaration of this class.
class TUnk7F20A894 : public TUnk7F20DA24 {
public:
    TUnk7F20A894() __asm__("fn_7F20A894");
    virtual ~TUnk7F20A894();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F20ADA8");
    virtual void Render() __asm__("fn_7F20B030");
    virtual void Unk13() __asm__("fn_7F20B050");

    void Unk7F20AE74(TINT a_iRunning) __asm__("fn_7F20AE74");
    void Unk7F20AEEC() __asm__("fn_7F20AEEC");
    void Unk7F20AF24(TFLOAT a_fUnk) __asm__("fn_7F20AF24");
    void Unk7F20AF38(TUINT32 a_uiColour) __asm__("fn_7F20AF38");
    void Unk7F20AF50() __asm__("fn_7F20AF50");

    TINT m_iUnkB4;               // 0xB4: the font
    TUnk7F20E4B0 *m_pUnkB8;      // 0xB8
    TUnk7F20E260 *m_pUnkBC;      // 0xBC
    TUnk7F2AE5C0 *m_pUnkC0;      // 0xC0
    TWCHAR m_awszUnkC4[0x40 / sizeof(TWCHAR)]; // 0xC4: the number
    TFLOAT m_fUnk104;            // 0x104
    TINT m_iUnk108;              // 0x108
    TUINT32 m_uiUnk10C;          // 0x10C
    TINT m_iUnk110;              // 0x110
    TFLOAT m_fUnk114;            // 0x114
};

#endif
