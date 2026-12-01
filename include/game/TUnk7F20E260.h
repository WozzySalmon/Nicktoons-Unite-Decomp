#ifndef GAME_TUNK7F20E260_H
#define GAME_TUNK7F20E260_H

#include "game/TUnkGUIElement.h"
#include "game/ALoadingScreenState.h"

// A picture element (0x124 bytes, constructor fn_7F20E260): a GUI element
// with its picture (a TUnk7F2AE5C0) at 0xB4. Its unit is still the
// original's code.
class TUnk7F20E260 : public TUnkGUIElement {
public:
    TUnk7F20E260() __asm__("fn_7F20E260");
    void Unk7F20E338(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F20E338");
    void Unk7F20E35C(TUnk7F2AECAC *a_pMaterial) __asm__("fn_7F20E35C");

    TUINT8 m_aUnk4C[0xB4 - 0x4C];
    TUnk7F2AE5C0 m_oPicture; // 0xB4
};

#endif
