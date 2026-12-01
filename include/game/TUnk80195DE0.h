#ifndef GAME_TUNK80195DE0_H
#define GAME_TUNK80195DE0_H

#include "game/TUnkGUIElement.h"

// The object in lbl_80195DE0 (0x44 bytes, vtable at 0x40). AApplication
// declares it locally; the front-end HUD code reaches the root GUI element
// through its 0x4.
class TUnk80195DE0 {
public:
    TUnk80195DE0() __asm__("fn_7F205A24");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F20A58C");
    virtual ~TUnk80195DE0();

    TUINT8 m_aUnk00[0x4];            // 0x0
    TUnkGUIElement *m_pUnk4;         // 0x4
    TUINT8 m_aUnk08[0x38];           // 0x8..0x3F

    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195DE0 *GetSingleton() { return ms_pSingleton; }
    static TUnk80195DE0 *ms_pSingleton __asm__("lbl_80195DE0");
};

#endif
