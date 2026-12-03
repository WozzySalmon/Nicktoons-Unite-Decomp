#ifndef GAME_TUNK7F20B2E8_H
#define GAME_TUNK7F20B2E8_H

#include "game/TUnk7F20E260.h"

// What the icon's owner has at 0x314 (a mode; 4 shows a special picture).
class TUnk7F20B2E8Owner {
public:
    TUINT8 m_aUnk00[0x314];
    TINT m_iUnk314; // 0x314
};

// A character's HUD icon with four animated pictures and two more (0x...
// bytes, constructor fn_7F20B2E8, code in game/Unk7F202744.cpp; vtable
// lbl_800A3A78).
class TUnk7F20B2E8 : public TUnk7F20DA24 {
public:
    TUnk7F20B2E8() __asm__("fn_7F20B2E8");
    virtual ~TUnk7F20B2E8();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F20BBBC");
    virtual void Unk13() __asm__("fn_7F20BF1C");

    void Unk7F20BBA8(TUINT32 a_uiColour) __asm__("fn_7F20BBA8");
    void Unk7F20BDA0() __asm__("fn_7F20BDA0");
    void Unk7F20BE24(TINT a_iRunning) __asm__("fn_7F20BE24");
    void Unk7F20BEEC(TFLOAT a_fUnk) __asm__("fn_7F20BEEC");
    void Unk7F20BEF8(TFLOAT a_fUnk) __asm__("fn_7F20BEF8");
    void Unk7F20BF04(TFLOAT a_fUnk) __asm__("fn_7F20BF04");
    void Unk7F20BF10(TFLOAT a_fUnk) __asm__("fn_7F20BF10");

    TUnk7F20B2E8Owner *m_pUnkB4; // 0xB4
    TINT m_iUnkB8;               // 0xB8
    TUnk7F20E260 *m_pUnkBC;      // 0xBC
    TUnkGUIElement *m_pUnkC0;    // 0xC0
    TUnk7F20E260 *m_pUnkC4;      // 0xC4
    TUnk7F20E260 *m_pUnkC8;      // 0xC8
    TUnkGUIElement *m_pUnkCC;    // 0xCC
    TUnk7F20E260 *m_pUnkD0;      // 0xD0
    TUINT32 m_uiUnkD4;           // 0xD4
};

#endif
