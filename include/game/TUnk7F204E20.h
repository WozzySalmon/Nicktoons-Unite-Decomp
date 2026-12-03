#ifndef GAME_TUNK7F204E20_H
#define GAME_TUNK7F204E20_H

#include "game/TUnk7F20B2E8.h"
#include "game/TUnk7F203F38.h"
#include "game/TUnk7F20CD9C.h"

// The HUD of a character (constructor fn_7F204E20, code in
// game/Unk7F202744.cpp; vtable lbl_800A35D8): the icons of TUnk7F20B2E8,
// two TUnk7F203F38 and TUnk7F20CD9C, which its functions pass the orders
// on to. ACamera.h has an older partial declaration of this class.
class TUnk7F204E20 : public TUnkGUIElement {
public:
    virtual ~TUnk7F204E20();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F2056C4");

    void Unk7F2056E4() __asm__("fn_7F2056E4");
    void Unk7F205708() __asm__("fn_7F205708");
    void Unk7F20572C() __asm__("fn_7F20572C");
    void Unk7F205750() __asm__("fn_7F205750");
    void Unk7F205774() __asm__("fn_7F205774");
    void Unk7F2057BC(TINT a_iRunning) __asm__("fn_7F2057BC");
    void Unk7F205814(TFLOAT a_fUnk) __asm__("fn_7F205814");
    void Unk7F2058F4(TINT a_iAnchor, TINT a_iPivot) __asm__("fn_7F2058F4");
    void Unk7F205918(TFLOAT a_fScale) __asm__("fn_7F205918");

    void *m_pUnk4C;            // 0x4C
    TINT m_iUnk50;             // 0x50
    TUnk7F20B2E8 *m_pUnk54;    // 0x54
    TUnk7F203F38 *m_pUnk58;    // 0x58
    TUnk7F203F38 *m_pUnk5C;    // 0x5C
    TINT m_iUnk60;             // 0x60
    TUnk7F20CD9C *m_pUnk64;    // 0x64
};

#endif
