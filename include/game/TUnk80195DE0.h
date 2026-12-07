#ifndef GAME_TUNK80195DE0_H
#define GAME_TUNK80195DE0_H

#include "game/TUnkGUIElement.h"

class TUnk7F2AECAC;

// The object in lbl_80195DE0 (0x44 bytes, vtable at 0x40). AApplication
// declares it locally; the front-end HUD code reaches the root GUI element
// through its 0x4.
class TUnk80195DE0 {
public:
    TUnk80195DE0() __asm__("fn_7F205A24");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F20A58C");
    virtual ~TUnk80195DE0();
    // Texture sections of the HUD's three icon tables (sorted by key; the
    // first returns the name at 0x4's table, the others at 0x14's).
    // TTRUE while a fly-through state is on.
    TBOOL Unk7F20A7EC();
    // Scales the HUD's root (0x24), and moves it.
    void Unk7F20A01C(TFLOAT a_fScale);
    void Unk7F20A088(TFLOAT a_fX, TFLOAT a_fY);
    TUnk7F2AECAC *Unk7F20992C(TINT a_iKey) __asm__("fn_7F20992C");
    TUnk7F2AECAC *Unk7F209A9C(TINT a_iKey) __asm__("fn_7F209A9C");
    TUnk7F2AECAC *Unk7F209C0C(TINT a_iKey) __asm__("fn_7F209C0C");

    TUINT8 m_aUnk00[0x4];            // 0x0
    TUnkGUIElement *m_pUnk4;         // 0x4
    TUINT8 m_aUnk08[0x1C];           // 0x8..0x23
    TUnkGUIElement *m_pUnk24;        // 0x24: the HUD's root
    TUnkGUIElement *m_pUnk28;        // 0x28
    TUINT8 m_aUnk2C[0x14];           // 0x2C..0x3F

    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195DE0 *GetSingleton() { return ms_pSingleton; }
    static TUnk80195DE0 *ms_pSingleton __asm__("lbl_80195DE0");
};

#endif
