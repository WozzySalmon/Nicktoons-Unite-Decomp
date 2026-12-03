#ifndef GAME_TUNK7F20E668_H
#define GAME_TUNK7F20E668_H

#include "game/TUnk7F219FDC.h"

// A HUD icon with six children and a counter that runs while it is shown
// (constructor fn_7F20E668, code in game/Unk7F202744.cpp; vtable lbl_800A4188).
class TUnk7F20E668 : public TUnk7F20DA24 {
public:
    TUnk7F20E668() __asm__("fn_7F20E668");
    virtual ~TUnk7F20E668();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F20ED80");
    virtual void Render() __asm__("fn_7F20EF18");

    // Starts (1) or stops the sound that goes with it.
    void Unk7F20EF38(TINT a_iOn) __asm__("fn_7F20EF38");

    TUnkGUIElement *m_pUnkB4;  // 0xB4
    TUnkGUIElement *m_pUnkB8;  // 0xB8
    TUnkGUIElement *m_pUnkBC;  // 0xBC
    TUnkGUIElement *m_pUnkC0;  // 0xC0
    TUnkGUIElement *m_pUnkC4;  // 0xC4
    TUnkGUIElement *m_pUnkC8;  // 0xC8
    TFLOAT m_fUnkCC;           // 0xCC
    TFLOAT m_fUnkD0;           // 0xD0
    TUINT8 m_aUnkD4[0x114 - 0xD4];
    TINT m_iUnk114;            // 0x114
    TINT m_iUnk118;            // 0x118: the sound's handle, -1 when none
    TINT m_iUnk11C;            // 0x11C
};

#endif
