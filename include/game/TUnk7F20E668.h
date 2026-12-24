#ifndef GAME_TUNK7F20E668_H
#define GAME_TUNK7F20E668_H

#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"

// A HUD icon with six children and a counter that runs while it is shown
// (constructor fn_7F20E668, code in game/TUnk7F20E668.cpp; vtable lbl_800A4188).
class TUnk7F20E668 : public TUnk7F20DA24 {
public:
    TUnk7F20E668(TINT a_iUnk, TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F20E668");
    virtual ~TUnk7F20E668();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();

    // Starts (1) or stops the sound that goes with it.
    void SetCountSound(TINT a_iOn);

    TUnk7F20E4B0 *m_pUnkB4;    // 0xB4
    T2GUIRectangle *m_pUnkB8;    // 0xB8
    TUnk7F20E4B0 *m_pUnkBC;    // 0xBC
    T2GUIRectangle *m_pUnkC0;    // 0xC0
    TUnk7F20E260 *m_pUnkC4;    // 0xC4
    T2GUIRectangle *m_pUnkC8;    // 0xC8
    TUnk7F20E668Counter m_oCounter; // 0xCC
};

#endif
