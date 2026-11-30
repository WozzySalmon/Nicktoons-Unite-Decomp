#ifndef GAME_TUNK7F01D9B8_H
#define GAME_TUNK7F01D9B8_H

#include "game/AHudElement.h"

// The message box AFriendEntity attaches to TUnk7F0154C0's HUD manager.
// Its constructor is fn_7F01D9B8 and its main vtable is lbl_800471D8; it
// derives from AHudElement and adds slots after AHudElement's eleven. Only
// the slots this unit calls are declared.
class TUnk7F01D9B8 : public AHudElement {
public:
    TUnk7F01D9B8();
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0175A8"); // slot 10
    virtual void Unk7F017438(TINT a_iUnk) __asm__("fn_7F017438");    // slot 12
};

#endif
