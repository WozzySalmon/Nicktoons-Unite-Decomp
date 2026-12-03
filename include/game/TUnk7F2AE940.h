#ifndef GAME_TUNK7F2AE940_H
#define GAME_TUNK7F2AE940_H

#include "game/TUnkGUIElement.h"

// A text element made by the GUI functions (0x64 bytes).
class TUnk7F2AE940 : public TUnkGUIElement {
public:
    TUnk7F2AE940() __asm__("fn_7F2AE940");
    // fn_7F2AE9A0, renamed so derived classes can call it.
    virtual ~TUnk7F2AE940();
    virtual void Render() __asm__("fn_7F2AEB88");
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) __asm__("fn_7F2AEA1C");
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F2AEBC0");

    void Unk7F2AEAB8(void *a_pCallback) __asm__("fn_7F2AEAB8");

    void *m_pUnk4C;  // 0x4C (the vtable pointer is at 0x48)
    TINT m_iUnk50;   // 0x50
    TFLOAT m_fUnk54; // 0x54
    TINT m_iUnk58;   // 0x58
    TINT m_iUnk5C;   // 0x5C
    TUINT8 m_aUnk60[0x4];
};

#endif
