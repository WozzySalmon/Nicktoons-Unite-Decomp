#ifndef GAME_TUNK7F203F38_H
#define GAME_TUNK7F203F38_H

#include "game/TUnk7F20E260.h"

// A HUD icon made of two animated pictures (0xCC bytes, constructor
// fn_7F203F38, code in game/Unk7F202744.cpp; vtable lbl_800A3340): a frame
// (0xB8), a copy of it (0xBC) and the icon (0xC4) in a holder (0xC8). It
// adds slot 18, which starts or stops both pictures' animations.
class TUnk7F203F38 : public TUnk7F20DA24 {
public:
    TUnk7F203F38(TINT a_iUnk, const TCHAR *a_szName) __asm__("fn_7F203F38");
    virtual ~TUnk7F203F38();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F204AC4");
    virtual void Unk13() __asm__("fn_7F204AE4");
    virtual void Unk18(TINT a_iActive) __asm__("fn_7F204950");

    // Sets the pictures' colour.
    void Unk7F204528(TUINT32 a_uiColour) __asm__("fn_7F204528");
    // Sets the second picture's colour.
    void Unk7F204548(TUINT32 a_uiColour) __asm__("fn_7F204548");
    void Unk7F204564(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F204564");
    void Unk7F2049D8(TINT a_iRunning) __asm__("fn_7F2049D8");
    void Unk7F204A50(TFLOAT a_fUnk) __asm__("fn_7F204A50");
    void Unk7F204A64(TFLOAT a_fUnk) __asm__("fn_7F204A64");
    void Unk7F204A78() __asm__("fn_7F204A78");

    TINT m_iUnkB4;               // 0xB4
    TUnk7F20E260 *m_pUnkB8;      // 0xB8
    TUnk7F20E260 *m_pUnkBC;      // 0xBC
    TUINT32 m_uiUnkC0;           // 0xC0
    TUnk7F2AE5C0 *m_pUnkC4;      // 0xC4
    TUnk7F2AE5C0 *m_pUnkC8;      // 0xC8
};

#endif
