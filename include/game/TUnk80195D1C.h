#ifndef GAME_TUNK80195D1C_H
#define GAME_TUNK80195D1C_H

#include "toshi/Defines.h"

class TUnk80195D1C { // 0x28 bytes, vtable at 0x24
public:
    TUnk80195D1C() __asm__("fn_7F1C76B4"); // fn_7F1C76B4
    virtual ~TUnk80195D1C();

    void Unk7F1C7740(TINT a_iIndex, TINT a_iDelta) __asm__("fn_7F1C7740");
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195D1C *ms_pSingleton __asm__("lbl_80195D1C");

    TINT m_unk00[0x24 / 4];
};

#endif
