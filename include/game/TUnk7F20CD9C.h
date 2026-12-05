#ifndef GAME_TUNK7F20CD9C_H
#define GAME_TUNK7F20CD9C_H

#include "game/TUnk7F20E260.h"

// A HUD icon of two animated pictures that shows what its owner (0xBC)
// picked (0x... bytes, constructor fn_7F20CD9C, code in game/Unk7F202744.cpp;
// vtable lbl_800A3D18).
class TUnk7F20CD9C : public TUnk7F20DA24 {
public:
    // a_pOwner has the weapon at 0x174 and the character at 0x318.
    TUnk7F20CD9C(void *a_pOwner, TFLOAT a_fUnk) __asm__("fn_7F20CD9C");
    virtual ~TUnk7F20CD9C();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Unk13() __asm__("fn_7F20D76C");

    // Colours the first picture: the huddata weapon colour with the second
    // picture's alpha (a_iMode 1) or white with its own alpha.
    void Unk7F20D260(TINT a_iMode);
    void Unk7F20D374() __asm__("fn_7F20D374");
    void Unk7F20D3C8() __asm__("fn_7F20D3C8");
    void Unk7F20D40C();
    void Unk7F20D49C() __asm__("fn_7F20D49C");
    void Unk7F20D4D0() __asm__("fn_7F20D4D0");
    // Show (1) or hide the first picture / the second.
    void Unk7F20D4DC(TINT a_iShown) __asm__("fn_7F20D4DC");
    void Unk7F20D508(TINT a_iShown) __asm__("fn_7F20D508");
    void Unk7F20D534() __asm__("fn_7F20D534");
    void Unk7F20D56C(TINT a_iRunning) __asm__("fn_7F20D56C");
    // Scale the first picture / the second.
    void Unk7F20D5E4(TFLOAT a_fScale);
    void Unk7F20D658(TFLOAT a_fScale);
    void Unk7F20D6CC(TINT a_iAnchor, TINT a_iPivot) __asm__("fn_7F20D6CC");
    // Switches the first picture between the character's two pictures.
    void Unk7F20D6DC(TINT a_iMode);
    void Unk7F20D758(TFLOAT a_fUnk) __asm__("fn_7F20D758");

    TUnk7F20E260 *m_pUnkB4; // 0xB4
    TUnk7F20E260 *m_pUnkB8; // 0xB8
    void *m_pUnkBC;         // 0xBC: the owner
    TINT m_iUnkC0;          // 0xC0
    TFLOAT m_fUnkC4;        // 0xC4
    TINT m_iUnkC8;          // 0xC8
    TINT m_iUnkCC;          // 0xCC
    TUINT32 m_uiUnkD0;      // 0xD0
};

#endif
