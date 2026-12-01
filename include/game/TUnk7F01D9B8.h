#ifndef GAME_TUNK7F01D9B8_H
#define GAME_TUNK7F01D9B8_H

#include "game/AHudElement.h"
#include "game/TUnk7F20DA24.h"

// The message box AFriendEntity attaches to TUnk7F0154C0's HUD manager.
// Its constructor is fn_7F01D9B8 and its main vtable is lbl_800471D8; it
// derives from AHudElement and adds slots after AHudElement's eleven. Only
// the slots this unit calls are declared.
class ASandy;

class TUnk7F01D9B8 : public AHudElement {
public:
    // Called by AFriendEntity's constructor with the character in r4.
    TUnk7F01D9B8(ASandy *a_pOwner) __asm__("fn_7F01D9B8");
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0175A8"); // slot 10
    virtual void Unk7F017438(TINT a_iUnk) __asm__("fn_7F017438");    // slot 12

    TUINT8 m_aUnk18[8];             // 0x18..0x1F
    TUnk7F20DA24 *m_pUnk20;  // 0x20
};

#endif
