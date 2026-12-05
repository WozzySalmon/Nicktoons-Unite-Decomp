#ifndef GAME_TUNK7F20C4B8_H
#define GAME_TUNK7F20C4B8_H

#include "game/TUnk7F20E260.h"

class APlayerEntity;

// A HUD icon with five children (constructor fn_7F20C4B8, code in
// game/Unk7F202744.cpp; vtable lbl_800A3C08).
class TUnk7F20C4B8 : public TUnk7F20DA24 {
public:
    // The icon of a_pPlayer (TNULL: none).
    TUnk7F20C4B8(APlayerEntity *a_pPlayer, TFLOAT a_fScale) __asm__("fn_7F20C4B8");
    virtual ~TUnk7F20C4B8();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F20CC48");

    void Unk7F20CD88(TUINT32 a_uiColour) __asm__("fn_7F20CD88");

    TUnkGUIElement *m_pUnkB4;    // 0xB4
    TUnkGUIElement *m_pUnkB8;    // 0xB8
    TUnkGUIElement *m_pUnkBC;    // 0xBC
    TUnkGUIElement *m_pUnkC0;    // 0xC0
    TUnk7F20E260 *m_pUnkC4;      // 0xC4
    TUnkGUIElement *m_pUnkC8;    // 0xC8
    TUINT8 m_aUnkCC[0x4C];       // 0xCC
};

#endif
