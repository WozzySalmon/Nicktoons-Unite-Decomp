#ifndef GAME_TUNK7F20A894_H
#define GAME_TUNK7F20A894_H

#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"

// A HUD counter (0x118 bytes, constructor fn_7F20A894, code in
// game/TUnk7F20A894.cpp; vtable lbl_800A3890): a number in a text element
// (0xB8) over a picture (0xBC) with a holder (0xC0). ACamera.h has an
// older partial declaration of this class.
class TUnk7F20A894 : public TUnk7F20DA24 {
public:
    TUnk7F20A894() __asm__("fn_7F20A894");
    virtual ~TUnk7F20A894();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();
    virtual void OnColourAnimationEnd();

    void SetFadesRunning(TINT a_iRunning);
    void StartFades();
    void SetFadeSpeed(TFLOAT a_fUnk);
    void SetTextColour(TUINT32 a_uiColour);
    // Shows the lives count; it flashes when the count changed.
    void UpdateLives();

    TINT m_iUnkB4;               // 0xB4: the font
    TUnk7F20E4B0 *m_pUnkB8;      // 0xB8
    TUnk7F20E260 *m_pUnkBC;      // 0xBC
    T2GUIRectangle *m_pUnkC0;      // 0xC0
    TWCHAR m_awszUnkC4[0x40 / sizeof(TWCHAR)]; // 0xC4: the number
    TFLOAT m_fUnk104;            // 0x104
    TINT m_iUnk108;              // 0x108
    TUINT32 m_uiUnk10C;          // 0x10C
    TINT m_iUnk110;              // 0x110
    TFLOAT m_fUnk114;            // 0x114
};

#endif
